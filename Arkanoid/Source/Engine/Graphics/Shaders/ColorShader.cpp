////////////////////////////////////////////////////////////////////////////////
// Filename: ColorShader.cpp
////////////////////////////////////////////////////////////////////////////////
#include "ColorShader.h"
#include <fstream>
#include <stdexcept>

using namespace DirectX;

// Helper macro for HRESULT checking.
#define HR(hr, msg) if(FAILED(hr)) { throw std::runtime_error(msg); }

ColorShader::ColorShader(ID3D11Device* device, HWND hwnd, const std::wstring& shaderFilename)
{
    Microsoft::WRL::ComPtr<ID3D10Blob> errorMessage;
    Microsoft::WRL::ComPtr<ID3D10Blob> vertexShaderBuffer;
    Microsoft::WRL::ComPtr<ID3D10Blob> pixelShaderBuffer;

    // --- 1. Compile Shaders from HLSL file ---

    // Compile the vertex shader.
    HRESULT result = D3DCompileFromFile(
        shaderFilename.c_str(),
        nullptr,
        nullptr,
        "ColorVertexShader", // Entry point function
        "vs_5_0",            // Target profile
        D3D10_SHADER_ENABLE_STRICTNESS,
        0,
        vertexShaderBuffer.GetAddressOf(),
        errorMessage.GetAddressOf()
    );
    if (FAILED(result))
    {
        if (errorMessage) OutputShaderErrorMessage(errorMessage.Get(), hwnd, shaderFilename);
        else MessageBoxW(hwnd, shaderFilename.c_str(), L"Missing Shader File", MB_OK);
        throw std::runtime_error("Failed to compile vertex shader from file.");
    }

    // Compile the pixel shader.
    result = D3DCompileFromFile(
        shaderFilename.c_str(),
        nullptr,
        nullptr,
        "ColorPixelShader", // Entry point function
        "ps_5_0",           // Target profile
        D3D10_SHADER_ENABLE_STRICTNESS,
        0,
        pixelShaderBuffer.GetAddressOf(),
        errorMessage.GetAddressOf()
    );
    if (FAILED(result))
    {
        if (errorMessage) OutputShaderErrorMessage(errorMessage.Get(), hwnd, shaderFilename);
        else MessageBoxW(hwnd, shaderFilename.c_str(), L"Missing Shader File", MB_OK);
        throw std::runtime_error("Failed to compile pixel shader from file.");
    }

    // --- 2. Create Shader Objects ---
    HR(device->CreateVertexShader(vertexShaderBuffer->GetBufferPointer(), vertexShaderBuffer->GetBufferSize(), nullptr, m_vertexShader.GetAddressOf()), "Failed to create vertex shader object.");
    HR(device->CreatePixelShader(pixelShaderBuffer->GetBufferPointer(), pixelShaderBuffer->GetBufferSize(), nullptr, m_pixelShader.GetAddressOf()), "Failed to create pixel shader object.");

    // --- 3. Create Input Layout ---
    // This layout must match the VertexInputType in the shader and the vertex struct in the model.
    // For the color shader, we only need the position.
    D3D11_INPUT_ELEMENT_DESC polygonLayout[1];
    polygonLayout[0] = { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 };

    HR(device->CreateInputLayout(polygonLayout, 1, vertexShaderBuffer->GetBufferPointer(), vertexShaderBuffer->GetBufferSize(), m_layout.GetAddressOf()), "Failed to create input layout.");

    // --- 4. Create Constant Buffers ---

    // Setup and create the matrix constant buffer.
    D3D11_BUFFER_DESC matrixBufferDesc{};
    matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
    matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    HR(device->CreateBuffer(&matrixBufferDesc, nullptr, m_matrixBuffer.GetAddressOf()), "Failed to create matrix constant buffer.");

    // Setup and create the color constant buffer.
    D3D11_BUFFER_DESC colorBufferDesc{};
    colorBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    colorBufferDesc.ByteWidth = sizeof(ColorBufferType);
    colorBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    colorBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    HR(device->CreateBuffer(&colorBufferDesc, nullptr, m_colorBuffer.GetAddressOf()), "Failed to create color constant buffer.");
}

void ColorShader::Render(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix, XMFLOAT4 color)
{
    // Set the shader parameters that it will use for rendering.
    SetShaderParameters(deviceContext, worldMatrix, viewMatrix, projectionMatrix, color);

    // Now render the prepared buffers with the shader.
    RenderShader(deviceContext, indexCount);
}

void ColorShader::SetShaderParameters(ID3D11DeviceContext* deviceContext, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix, XMFLOAT4 color)
{
    D3D11_MAPPED_SUBRESOURCE mappedResource;

    // --- Transpose and update the matrix buffer (for the vertex shader) ---
    HR(deviceContext->Map(m_matrixBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource), "Failed to map matrix buffer.");
    MatrixBufferType* matrixDataPtr = static_cast<MatrixBufferType*>(mappedResource.pData);
    matrixDataPtr->world = XMMatrixTranspose(worldMatrix);
    matrixDataPtr->view = XMMatrixTranspose(viewMatrix);
    matrixDataPtr->projection = XMMatrixTranspose(projectionMatrix);
    deviceContext->Unmap(m_matrixBuffer.Get(), 0);
    deviceContext->VSSetConstantBuffers(0, 1, m_matrixBuffer.GetAddressOf()); // b0 in HLSL

    // --- Update the color buffer (for the pixel shader) ---
    HR(deviceContext->Map(m_colorBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource), "Failed to map color buffer.");
    ColorBufferType* colorDataPtr = static_cast<ColorBufferType*>(mappedResource.pData);
    colorDataPtr->color = color;
    deviceContext->Unmap(m_colorBuffer.Get(), 0);
    deviceContext->PSSetConstantBuffers(0, 1, m_colorBuffer.GetAddressOf());
}

void ColorShader::RenderShader(ID3D11DeviceContext* deviceContext, int indexCount)
{
    // Set the vertex input layout.
    deviceContext->IASetInputLayout(m_layout.Get());

    // Set the vertex and pixel shaders that will be used to render.
    deviceContext->VSSetShader(m_vertexShader.Get(), nullptr, 0);
    deviceContext->PSSetShader(m_pixelShader.Get(), nullptr, 0);

    // Render the geometry.
    deviceContext->DrawIndexed(indexCount, 0, 0);
}

void ColorShader::OutputShaderErrorMessage(ID3D10Blob* errorMessage, HWND hwnd, const std::wstring& shaderFilename)
{
    char* compileErrors = static_cast<char*>(errorMessage->GetBufferPointer());
    size_t bufferSize = errorMessage->GetBufferSize();
    std::ofstream fout("shader-error.txt");
    fout.write(compileErrors, bufferSize);
    fout.close();
    MessageBoxW(hwnd, L"Error compiling shader. Check shader-error.txt for message.", shaderFilename.c_str(), MB_OK);
}