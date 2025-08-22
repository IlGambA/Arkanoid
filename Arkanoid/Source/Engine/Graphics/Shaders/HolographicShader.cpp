////////////////////////////////////////////////////////////////////////////////
// Filename: HolographicShader.cpp
////////////////////////////////////////////////////////////////////////////////
#include "HolographicShader.h"
#include <d3dcompiler.h>
#include <fstream>
#include <stdexcept>
#include <comdef.h>

using namespace DirectX;

// Helper macro for HRESULT checking. Throws a runtime_error with a detailed message on failure.
#define HR(hr, msg) if(FAILED(hr)) { _com_error err(hr); std::wstring errMsg = err.ErrorMessage(); throw std::runtime_error(std::string(msg) + "\nHRESULT: " + std::to_string(hr) + "\n" + std::string(errMsg.begin(), errMsg.end())); }

HolographicShader::HolographicShader(ID3D11Device* device, HWND hwnd, const std::wstring& shaderFilename)
{
    // Verify that the constant buffer size is correctly aligned.
    static_assert(sizeof(HologramBufferType) % 16 == 0, "HologramBufferType size must be a multiple of 16.");

    Microsoft::WRL::ComPtr<ID3D10Blob> errorMessage;
    Microsoft::WRL::ComPtr<ID3D10Blob> vertexShaderBuffer;
    Microsoft::WRL::ComPtr<ID3D10Blob> pixelShaderBuffer;

    // --- 1. Compile Shaders ---
    HRESULT result = D3DCompileFromFile(shaderFilename.c_str(), nullptr, nullptr, "HolographicVertexShader", "vs_5_0", D3D10_SHADER_ENABLE_STRICTNESS, 0,
        vertexShaderBuffer.GetAddressOf(), errorMessage.GetAddressOf());
    if (FAILED(result))
    {
        if (errorMessage) OutputShaderErrorMessage(errorMessage.Get(), hwnd, shaderFilename);
        else MessageBoxW(hwnd, shaderFilename.c_str(), L"Missing Shader File", MB_OK);
        throw std::runtime_error("Failed to compile HolographicVertexShader.");
    }

    result = D3DCompileFromFile(shaderFilename.c_str(), nullptr, nullptr, "HolographicPixelShader", "ps_5_0", D3D10_SHADER_ENABLE_STRICTNESS, 0,
        pixelShaderBuffer.GetAddressOf(), errorMessage.GetAddressOf());
    if (FAILED(result))
    {
        if (errorMessage) OutputShaderErrorMessage(errorMessage.Get(), hwnd, shaderFilename);
        else MessageBoxW(hwnd, shaderFilename.c_str(), L"Missing Shader File", MB_OK);
        throw std::runtime_error("Failed to compile HolographicPixelShader.");
    }

    // --- 2. Create Shader Objects ---
    HR(device->CreateVertexShader(vertexShaderBuffer->GetBufferPointer(), vertexShaderBuffer->GetBufferSize(), nullptr, m_vertexShader.GetAddressOf()), "Failed to create vertex shader.");
    HR(device->CreatePixelShader(pixelShaderBuffer->GetBufferPointer(), pixelShaderBuffer->GetBufferSize(), nullptr, m_pixelShader.GetAddressOf()), "Failed to create pixel shader.");

    // --- 3. Create Input Layout ---
    D3D11_INPUT_ELEMENT_DESC polygonLayout[] =
    {
        // --- Vertex Data (from buffer 0) ---
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },

        // --- Instance Data (from buffer 1) ---
        // 4x4 matrix
        { "INSTANCE_WORLD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
        { "INSTANCE_WORLD", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 16, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
        { "INSTANCE_WORLD", 2, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 32, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
        { "INSTANCE_WORLD", 3, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 48, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
        { "INSTANCE_COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 64, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
        { "INSTANCE_DISSOLVE", 0, DXGI_FORMAT_R32_FLOAT, 1, 80, D3D11_INPUT_PER_INSTANCE_DATA, 1 }
    };

    HR(device->CreateInputLayout(polygonLayout, ARRAYSIZE(polygonLayout), vertexShaderBuffer->GetBufferPointer(), vertexShaderBuffer->GetBufferSize(), m_layout.GetAddressOf()), "Failed to create input layout.");
    // --- 4. Create Constant Buffers ---
    D3D11_BUFFER_DESC bufferDesc;

    // Matrix constant buffer
    ZeroMemory(&bufferDesc, sizeof(bufferDesc));
    bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    bufferDesc.ByteWidth = sizeof(MatrixBufferType);
    bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    HR(device->CreateBuffer(&bufferDesc, nullptr, m_matrixBuffer.GetAddressOf()), "Failed to create matrix constant buffer.");

    // Hologram constant buffer
    ZeroMemory(&bufferDesc, sizeof(bufferDesc));
    bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    bufferDesc.ByteWidth = sizeof(HologramBufferType);
    bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    HR(device->CreateBuffer(&bufferDesc, nullptr, m_hologramBuffer.GetAddressOf()), "Failed to create hologram constant buffer.");

    // --- 5. Create Sampler State ---
    D3D11_SAMPLER_DESC samplerDesc;
    ZeroMemory(&samplerDesc, sizeof(samplerDesc));
    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
    HR(device->CreateSamplerState(&samplerDesc, m_samplerState.GetAddressOf()), "Failed to create sampler state.");
}

void HolographicShader::RenderInstanced(ID3D11DeviceContext* context, int indexCount, int instanceCount,
    XMMATRIX view, XMMATRIX projection,
    ID3D11ShaderResourceView* circuitTexture, ID3D11ShaderResourceView* noiseTexture,
    float time)
{
    D3D11_MAPPED_SUBRESOURCE mappedResource;

    // Matrix Buffer (VS)
    HR(context->Map(m_matrixBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource), "Failed to map matrix buffer.");
    MatrixBufferType* matrixDataPtr = static_cast<MatrixBufferType*>(mappedResource.pData);
    matrixDataPtr->viewMatrix = XMMatrixTranspose(view);
    matrixDataPtr->projectionMatrix = XMMatrixTranspose(projection);
    context->Unmap(m_matrixBuffer.Get(), 0);
    context->VSSetConstantBuffers(0, 1, m_matrixBuffer.GetAddressOf());

    // Hologram Buffer (PS)
    HR(context->Map(m_hologramBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource), "Failed to map hologram buffer.");
    HologramBufferType* hologramDataPtr = static_cast<HologramBufferType*>(mappedResource.pData);
    hologramDataPtr->totalTime = time;
    context->Unmap(m_hologramBuffer.Get(), 0);
    context->PSSetConstantBuffers(1, 1, m_hologramBuffer.GetAddressOf());

    // --- 2. Bind Resources ---
    ID3D11ShaderResourceView* textures[] = { circuitTexture, noiseTexture };
    context->PSSetShaderResources(0, 2, textures);
    context->PSSetSamplers(0, 1, m_samplerState.GetAddressOf());

    // --- 3. Set Pipeline State and Draw ---
    context->IASetInputLayout(m_layout.Get());
    context->VSSetShader(m_vertexShader.Get(), nullptr, 0);
    context->PSSetShader(m_pixelShader.Get(), nullptr, 0);
    context->DrawIndexedInstanced(indexCount, instanceCount, 0, 0, 0);
}

void HolographicShader::OutputShaderErrorMessage(ID3D10Blob* errorMessage, HWND hwnd, const std::wstring& shaderFilename)
{
    char* compileErrors = static_cast<char*>(errorMessage->GetBufferPointer());
    size_t bufferSize = errorMessage->GetBufferSize();
    std::ofstream fout("shader-error.txt");
    fout.write(compileErrors, bufferSize);
    fout.close();
    MessageBoxW(hwnd, L"Error compiling shader. Check shader-error.txt for message.", shaderFilename.c_str(), MB_OK);
}