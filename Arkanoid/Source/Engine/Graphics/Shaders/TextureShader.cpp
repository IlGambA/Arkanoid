////////////////////////////////////////////////////////////////////////////////
// Filename: TextureShader.cpp
////////////////////////////////////////////////////////////////////////////////
#include "TextureShader.h"
#include <fstream>
#include <stdexcept>

using namespace DirectX;

TextureShader::TextureShader(ID3D11Device* device, HWND hwnd, const std::wstring& shaderFilename)
{
    Microsoft::WRL::ComPtr<ID3D10Blob> errorMessage;
    Microsoft::WRL::ComPtr<ID3D10Blob> vertexShaderBuffer;
    Microsoft::WRL::ComPtr<ID3D10Blob> pixelShaderBuffer;

    // Compile the vertex shader code.
    HRESULT result = D3DCompileFromFile(shaderFilename.c_str(), nullptr, nullptr, "TextureVertexShader", "vs_5_0", D3D10_SHADER_ENABLE_STRICTNESS, 0,
        vertexShaderBuffer.GetAddressOf(), errorMessage.GetAddressOf());
    if (FAILED(result))
    {
        if (errorMessage)
        {
            OutputShaderErrorMessage(errorMessage.Get(), hwnd, shaderFilename);
        }
        else
        {
            MessageBoxW(hwnd, shaderFilename.c_str(), L"Missing Shader File", MB_OK);
        }
        throw std::runtime_error("Failed to compile vertex shader.");
    }

    // Compile the pixel shader code.
    result = D3DCompileFromFile(shaderFilename.c_str(), nullptr, nullptr, "TexturePixelShader", "ps_5_0", D3D10_SHADER_ENABLE_STRICTNESS, 0,
        pixelShaderBuffer.GetAddressOf(), errorMessage.GetAddressOf());
    if (FAILED(result))
    {
        if (errorMessage)
        {
            OutputShaderErrorMessage(errorMessage.Get(), hwnd, shaderFilename);
        }
        else
        {
            MessageBoxW(hwnd, shaderFilename.c_str(), L"Missing Shader File", MB_OK);
        }
        throw std::runtime_error("Failed to compile pixel shader.");
    }

    // Create the vertex and pixel shaders from the buffers.
    result = device->CreateVertexShader(vertexShaderBuffer->GetBufferPointer(), vertexShaderBuffer->GetBufferSize(), nullptr, m_vertexShader.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("CreateVertexShader Error in TextureShader Class"); }
    result = device->CreatePixelShader(pixelShaderBuffer->GetBufferPointer(), pixelShaderBuffer->GetBufferSize(), nullptr, m_pixelShader.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("CreatePixelShader Error in TextureShader Class"); }

    // Create the vertex input layout description.
    D3D11_INPUT_ELEMENT_DESC polygonLayout[2];
    polygonLayout[0] = { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 };
    polygonLayout[1] = { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 };

    // Create the vertex input layout.
    result = device->CreateInputLayout(polygonLayout, 2, vertexShaderBuffer->GetBufferPointer(), vertexShaderBuffer->GetBufferSize(), m_layout.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("CreateInputLayout Error in TextureShader Class"); }


    // Setup the description of the dynamic matrix constant buffer.
    D3D11_BUFFER_DESC matrixBufferDesc{};
    matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
    matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    // Create the constant buffer.
    result = device->CreateBuffer(&matrixBufferDesc, nullptr, m_matrixBuffer.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("CreateBuffer Error in TextureShader Class"); }

    // Create a texture sampler state description.
    D3D11_SAMPLER_DESC samplerDesc{};
    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

    // Create the texture sampler state.
    result = device->CreateSamplerState(&samplerDesc, m_sampleState.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("CreateSamplerState Error in TextureShader Class"); }
}

void TextureShader::Render(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix,
    XMMATRIX viewMatrix, XMMATRIX projectionMatrix, ID3D11ShaderResourceView* texture)
{
    // Set the shader parameters that it will use for rendering.
    SetShaderParameters(deviceContext, worldMatrix, viewMatrix, projectionMatrix, texture);

    // Now render the prepared buffers with the shader.
    RenderShader(deviceContext, indexCount);
}

void TextureShader::SetShaderParameters(ID3D11DeviceContext* deviceContext, XMMATRIX worldMatrix,
    XMMATRIX viewMatrix, XMMATRIX projectionMatrix, ID3D11ShaderResourceView* texture)
{
    HRESULT result;
    // Transpose the matrices to prepare them for the shader.
    worldMatrix = XMMatrixTranspose(worldMatrix);
    viewMatrix = XMMatrixTranspose(viewMatrix);
    projectionMatrix = XMMatrixTranspose(projectionMatrix);

    // Lock the constant buffer so it can be written to.
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    result = deviceContext->Map(m_matrixBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(result)) { throw std::runtime_error("Map Error in TextureShader Class"); }

    // Get a pointer to the data in the constant buffer.
    MatrixBufferType* dataPtr = static_cast<MatrixBufferType*>(mappedResource.pData);

    // Copy the matrices into the constant buffer.
    dataPtr->world = worldMatrix;
    dataPtr->view = viewMatrix;
    dataPtr->projection = projectionMatrix;

    // Unlock the constant buffer.
    deviceContext->Unmap(m_matrixBuffer.Get(), 0);

    // Set the constant buffer in the vertex shader.
    deviceContext->VSSetConstantBuffers(0, 1, m_matrixBuffer.GetAddressOf());

    // Set shader texture resource in the pixel shader.
    deviceContext->PSSetShaderResources(0, 1, &texture);
}

void TextureShader::RenderShader(ID3D11DeviceContext* deviceContext, int indexCount)
{
    // Set the vertex input layout.
    deviceContext->IASetInputLayout(m_layout.Get());

    // Set the vertex and pixel shaders that will be used to render.
    deviceContext->VSSetShader(m_vertexShader.Get(), nullptr, 0);
    deviceContext->PSSetShader(m_pixelShader.Get(), nullptr, 0);

    // Set the sampler state in the pixel shader.
    deviceContext->PSSetSamplers(0, 1, m_sampleState.GetAddressOf());

    // Render the geometry.
    deviceContext->DrawIndexed(indexCount, 0, 0);
}

void TextureShader::OutputShaderErrorMessage(ID3D10Blob* errorMessage, HWND hwnd, const std::wstring& shaderFilename)
{
    char* compileErrors = static_cast<char*>(errorMessage->GetBufferPointer());
    size_t bufferSize = errorMessage->GetBufferSize();

    std::ofstream fout("shader-error.txt");
    fout.write(compileErrors, bufferSize);
    fout.close();

    MessageBoxW(hwnd, L"Error compiling shader. Check shader-error.txt for message.", shaderFilename.c_str(), MB_OK);
}