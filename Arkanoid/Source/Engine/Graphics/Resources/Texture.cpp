////////////////////////////////////////////////////////////////////////////////
// Filename: Texture.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Texture.h"
#include <fstream>
#include <stdexcept>

Texture::Texture(ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::string& filename)
{
    HRESULT result;
    // Load the Targa image data into a std::vector.
    std::vector<unsigned char> targaData;
    LoadTarga32Bit(filename, targaData);

    // Setup the description of the texture.
    D3D11_TEXTURE2D_DESC textureDesc{};
    textureDesc.Height = m_height;
    textureDesc.Width = m_width;
    textureDesc.MipLevels = 0; // Generate all mip levels.
    textureDesc.ArraySize = 1;
    textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    textureDesc.SampleDesc.Count = 1;
    textureDesc.SampleDesc.Quality = 0;
    textureDesc.Usage = D3D11_USAGE_DEFAULT;
    textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
    textureDesc.CPUAccessFlags = 0;
    textureDesc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;

    // Create the empty texture.
    result = device->CreateTexture2D(&textureDesc, nullptr, m_texture.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("CreateTexture2D Error in Texture Class"); }


    // Set the row pitch of the targa image data.
    unsigned int rowPitch = (m_width * 4) * sizeof(unsigned char);

    // Copy the targa image data into the texture.
    deviceContext->UpdateSubresource(m_texture.Get(), 0, nullptr, targaData.data(), rowPitch, 0);

    // Setup the shader resource view description.
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc{};
    srvDesc.Format = textureDesc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = -1; // Use all mip levels.

    // Create the shader resource view for the texture.
    result = device->CreateShaderResourceView(m_texture.Get(), &srvDesc, m_textureView.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("CreateShaderResourceView Error in Texture Class"); }
    // Generate mipmaps for this texture.
    deviceContext->GenerateMips(m_textureView.Get());
}

void Texture::LoadTarga32Bit(const std::string& filename, std::vector<unsigned char>& targaData)
{
    std::ifstream file(filename, std::ios::binary);
    if (!file)
    {
        throw std::runtime_error("Could not open Targa file: " + filename);
    }

    TargaHeader targaFileHeader;
    file.read(reinterpret_cast<char*>(&targaFileHeader), sizeof(TargaHeader));
    if (!file)
    {
        throw std::runtime_error("Error reading Targa header for file: " + filename);
    }

    m_width = targaFileHeader.width;
    m_height = targaFileHeader.height;
    int bpp = targaFileHeader.bpp;

    if (bpp != 32)
    {
        throw std::runtime_error("Targa file is not 32-bit: " + filename);
    }

    int imageSize = m_width * m_height * 4;
    std::vector<unsigned char> targaImage(imageSize);

    file.read(reinterpret_cast<char*>(targaImage.data()), imageSize);
    if (!file)
    {
        throw std::runtime_error("Error reading Targa image data for file: " + filename);
    }

    targaData.resize(imageSize);

    int index = 0;
    int k = (m_width * m_height * 4) - (m_width * 4);

    // Targa format is stored upside down and in BGR order, so we need to convert it to RGBA.
    for (int j = 0; j < m_height; j++)
    {
        for (int i = 0; i < m_width; i++)
        {
            targaData[index + 0] = targaImage[k + 2]; // Red
            targaData[index + 1] = targaImage[k + 1]; // Green
            targaData[index + 2] = targaImage[k + 0]; // Blue
            targaData[index + 3] = targaImage[k + 3]; // Alpha

            k += 4;
            index += 4;
        }
        k -= (m_width * 8);
    }
}