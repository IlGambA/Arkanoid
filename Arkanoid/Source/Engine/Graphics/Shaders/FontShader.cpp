////////////////////////////////////////////////////////////////////////////////
// Filename: FontShader.cpp
////////////////////////////////////////////////////////////////////////////////
#include "FontShader.h"
#include <fstream>
#include <stdexcept>

using namespace DirectX;

FontShader::FontShader(ID3D11Device* device, HWND hwnd, const std::wstring& shaderFilename)
{
    Microsoft::WRL::ComPtr<ID3D10Blob> errorMessage;
    Microsoft::WRL::ComPtr<ID3D10Blob> vertexShaderBuffer;
    Microsoft::WRL::ComPtr<ID3D10Blob> pixelShaderBuffer;

    // Compile the vertex shader.
    HRESULT result = D3DCompileFromFile(shaderFilename.c_str(), nullptr, nullptr, "FontVertexShader", "vs_5_0", D3D10_SHADER_ENABLE_STRICTNESS, 0,
        vertexShaderBuffer.GetAddressOf(), errorMessage.GetAddressOf());
    if (FAILED(result))
    {
        if (errorMessage) OutputShaderErrorMessage(errorMessage.Get(), hwnd, shaderFilename);
        else MessageBoxW(hwnd, shaderFilename.c_str(), L"Missing Shader File", MB_OK);
        throw std::runtime_error("Failed to compile vertex shader.");
    }

    // Compile the pixel shader.
    result = D3DCompileFromFile(shaderFilename.c_str(), nullptr, nullptr, "FontPixelShader", "ps_5_0", D3D10_SHADER_ENABLE_STRICTNESS, 0,
        pixelShaderBuffer.GetAddressOf(), errorMessage.GetAddressOf());
    if (FAILED(result))
    {
        if (errorMessage) OutputShaderErrorMessage(errorMessage.Get(), hwnd, shaderFilename);
        else MessageBoxW(hwnd, shaderFilename.c_str(), L"Missing Shader File", MB_OK);
        throw std::runtime_error("Failed to compile pixel shader.");
    }

    // Create the shader objects.
    result = device->CreateVertexShader(vertexShaderBuffer->GetBufferPointer(), vertexShaderBuffer->GetBufferSize(), nullptr, m_vertexShader.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in FontShader Class"); }

    result = device->CreatePixelShader(pixelShaderBuffer->GetBufferPointer(), pixelShaderBuffer->GetBufferSize(), nullptr, m_pixelShader.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in FontShader Class"); }

    // Create the vertex input layout.
    D3D11_INPUT_ELEMENT_DESC polygonLayout[2];
    polygonLayout[0] = { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 };
    polygonLayout[1] = { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 };
    result = device->CreateInputLayout(polygonLayout, 2, vertexShaderBuffer->GetBufferPointer(), vertexShaderBuffer->GetBufferSize(), m_layout.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in FontShader Class"); }


    // Setup and create the matrix constant buffer.
    D3D11_BUFFER_DESC matrixBufferDesc{};
    matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
    matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    result = device->CreateBuffer(&matrixBufferDesc, nullptr, m_matrixBuffer.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in FontShader Class"); }

    // Setup and create the pixel color constant buffer.
    D3D11_BUFFER_DESC pixelBufferDesc{};
    pixelBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    pixelBufferDesc.ByteWidth = sizeof(PixelBufferType);
    pixelBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    pixelBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    result = device->CreateBuffer(&pixelBufferDesc, nullptr, m_pixelBuffer.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in FontShader Class"); }

    // Create the texture sampler state.
    D3D11_SAMPLER_DESC samplerDesc{};
    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
    result = device->CreateSamplerState(&samplerDesc, m_sampleState.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in FontShader Class"); }

}

void FontShader::Render(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix,
    XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
    ID3D11ShaderResourceView* texture, XMFLOAT4 pixelColor)
{
    SetShaderParameters(deviceContext, worldMatrix, viewMatrix, projectionMatrix, texture, pixelColor);
    RenderShader(deviceContext, indexCount);
}

void FontShader::SetShaderParameters(ID3D11DeviceContext* deviceContext, XMMATRIX worldMatrix,
    XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
    ID3D11ShaderResourceView* texture, XMFLOAT4 pixelColor)
{
    HRESULT result;
    // === Set Matrix Buffer (for Vertex Shader) ===
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    result = deviceContext->Map(m_matrixBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in FontShader Class"); }

    MatrixBufferType* matrixDataPtr = static_cast<MatrixBufferType*>(mappedResource.pData);
    matrixDataPtr->world = XMMatrixTranspose(worldMatrix);
    matrixDataPtr->view = XMMatrixTranspose(viewMatrix);
    matrixDataPtr->projection = XMMatrixTranspose(projectionMatrix);
    deviceContext->Unmap(m_matrixBuffer.Get(), 0);
    deviceContext->VSSetConstantBuffers(0, 1, m_matrixBuffer.GetAddressOf());

    // === Set Pixel Color Buffer (for Pixel Shader) ===
    result = deviceContext->Map(m_pixelBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in FontShader Class"); }

    PixelBufferType* pixelDataPtr = static_cast<PixelBufferType*>(mappedResource.pData);
    pixelDataPtr->pixelColor = pixelColor;
    deviceContext->Unmap(m_pixelBuffer.Get(), 0);
    deviceContext->PSSetConstantBuffers(0, 1, m_pixelBuffer.GetAddressOf());

    // === Set Texture Resource (for Pixel Shader) ===
    deviceContext->PSSetShaderResources(0, 1, &texture);
}

void FontShader::RenderShader(ID3D11DeviceContext* deviceContext, int indexCount)
{
    deviceContext->IASetInputLayout(m_layout.Get());
    deviceContext->VSSetShader(m_vertexShader.Get(), nullptr, 0);
    deviceContext->PSSetShader(m_pixelShader.Get(), nullptr, 0);
    deviceContext->PSSetSamplers(0, 1, m_sampleState.GetAddressOf());
    deviceContext->DrawIndexed(indexCount, 0, 0);
}

void FontShader::OutputShaderErrorMessage(ID3D10Blob* errorMessage, HWND hwnd, const std::wstring& shaderFilename)
{
    char* compileErrors = static_cast<char*>(errorMessage->GetBufferPointer());
    size_t bufferSize = errorMessage->GetBufferSize();
    std::ofstream fout("shader-error.txt");
    fout.write(compileErrors, bufferSize);
    fout.close();
    MessageBoxW(hwnd, L"Error compiling shader. Check shader-error.txt for message.", shaderFilename.c_str(), MB_OK);
}