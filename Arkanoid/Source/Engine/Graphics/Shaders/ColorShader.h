////////////////////////////////////////////////////////////////////////////////
// Filename: ColorShader.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <d3d11.h>
#include <directxmath.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <string>

class ColorShader
{
private:
    // Constant buffer for transformation matrices (matches color.hlsl)
    struct MatrixBufferType
    {
        DirectX::XMMATRIX world;
        DirectX::XMMATRIX view;
        DirectX::XMMATRIX projection;
    };

    // Constant buffer for the solid color (matches color.hlsl)
    struct ColorBufferType
    {
        DirectX::XMFLOAT4 color;
    };

public:
    // Constructor compiles the shaders and creates all necessary D3D11 resources.
    ColorShader(ID3D11Device* device, HWND hwnd, const std::wstring& shaderFilename);
    ~ColorShader() = default;

    // Sets the shader parameters and issues the draw call.
    void Render(
        ID3D11DeviceContext* deviceContext,
        int indexCount,
        DirectX::XMMATRIX worldMatrix,
        DirectX::XMMATRIX viewMatrix,
        DirectX::XMMATRIX projectionMatrix,
        DirectX::XMFLOAT4 color
    );

private:
    // Helper function to set shader parameters before rendering.
    void SetShaderParameters(
        ID3D11DeviceContext* deviceContext,
        DirectX::XMMATRIX worldMatrix,
        DirectX::XMMATRIX viewMatrix,
        DirectX::XMMATRIX projectionMatrix,
        DirectX::XMFLOAT4 color
    );

    // Helper function to set the shaders as active and draw.
    void RenderShader(ID3D11DeviceContext* deviceContext, int indexCount);

    // Helper to output shader compilation errors to a file.
    void OutputShaderErrorMessage(ID3D10Blob* errorMessage, HWND hwnd, const std::wstring& shaderFilename);

private:
    // DirectX COM interface pointers, managed by ComPtr for automatic release.
    Microsoft::WRL::ComPtr<ID3D11VertexShader> m_vertexShader;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> m_pixelShader;
    Microsoft::WRL::ComPtr<ID3D11InputLayout> m_layout;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_matrixBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_colorBuffer;
};