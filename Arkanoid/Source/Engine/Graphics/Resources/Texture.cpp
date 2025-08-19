////////////////////////////////////////////////////////////////////////////////
// Filename: Texture.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Texture.h"
#include <wincodec.h>
#include <stdexcept>
#define HR(hr, msg) if(FAILED(hr)) { throw std::runtime_error(msg); }
Texture::Texture(ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::wstring& filename)
{
    Microsoft::WRL::ComPtr<IWICImagingFactory> wicFactory;
    HR(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(wicFactory.GetAddressOf())), "Failed to create WIC factory.");

    Microsoft::WRL::ComPtr<IWICBitmapDecoder> decoder;
    HR(wicFactory->CreateDecoderFromFilename(filename.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad, decoder.GetAddressOf()), "Failed to create WIC decoder from file.");

    Microsoft::WRL::ComPtr<IWICBitmapFrameDecode> frame;
    HR(decoder->GetFrame(0, frame.GetAddressOf()), "Failed to get WIC frame.");

    UINT width, height;
    HR(frame->GetSize(&width, &height), "Failed to get image size.");
    m_width = static_cast<int>(width);
    m_height = static_cast<int>(height);

    // We need the image in a D3D11-compatible format. 32-bit RGBA is perfect.
    WICPixelFormatGUID pixelFormat;
    HR(frame->GetPixelFormat(&pixelFormat), "Failed to get pixel format.");

    Microsoft::WRL::ComPtr<IWICFormatConverter> converter;
    HR(wicFactory->CreateFormatConverter(converter.GetAddressOf()), "Failed to create WIC format converter.");

    BOOL canConvert = FALSE;
    HR(converter->CanConvert(pixelFormat, GUID_WICPixelFormat32bppPBGRA, &canConvert), "Failed to check format conversion.");
    if (!canConvert)
    {
        throw std::runtime_error("WIC cannot convert image to 32bpp PBGRA.");
    }

    HR(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.f, WICBitmapPaletteTypeMedianCut), "Failed to initialize WIC converter.");

    // Get the raw pixel data in the correct format.
    UINT stride = width * 4; // 4 bytes per pixel (RGBA)
    UINT bufferSize = stride * height;
    std::vector<BYTE> pixelBuffer(bufferSize);
    HR(converter->CopyPixels(nullptr, stride, bufferSize, pixelBuffer.data()), "Failed to copy pixels using WIC.");

    // --- Create the D3D11 Texture from the pixel data ---
    D3D11_TEXTURE2D_DESC textureDesc{};
    textureDesc.Width = width;
    textureDesc.Height = height;
    textureDesc.MipLevels = 0; // Generate all mip levels
    textureDesc.ArraySize = 1;
    textureDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM; // Standard 32-bit format
    textureDesc.SampleDesc.Count = 1;
    textureDesc.Usage = D3D11_USAGE_DEFAULT;
    textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
    textureDesc.CPUAccessFlags = 0;
    textureDesc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;

    HR(device->CreateTexture2D(&textureDesc, nullptr, m_texture.GetAddressOf()), "Failed to create D3D11 texture.");

    // Copy the image data into the texture
    deviceContext->UpdateSubresource(m_texture.Get(), 0, nullptr, pixelBuffer.data(), stride, 0);

    // Create the shader resource view
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc{};
    srvDesc.Format = textureDesc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = -1; // Use all mip levels

    HR(device->CreateShaderResourceView(m_texture.Get(), &srvDesc, m_textureView.GetAddressOf()), "Failed to create shader resource view.");

    // Generate mipmaps for better quality when scaling down
    deviceContext->GenerateMips(m_textureView.Get());
}
