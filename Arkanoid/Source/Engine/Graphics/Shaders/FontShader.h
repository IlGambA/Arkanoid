////////////////////////////////////////////////////////////////////////////////
// Filename: FontShader.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <d3d11.h>
#include <d3dcompiler.h>
#include <directxmath.h>
#include <wrl/client.h>
#include <string>

class FontShader
{
private:
    // Constant buffer for matrices.
    struct MatrixBufferType
    {
        DirectX::XMMATRIX world;
        DirectX::XMMATRIX view;
        DirectX::XMMATRIX projection;
    };

    // Constant buffer for pixel color.
    struct PixelBufferType
    {
        DirectX::XMFLOAT4 pixelColor;
    };

public:
    // Constructor compiles shaders and creates D3D objects.
    FontShader(ID3D11Device* device, HWND hwnd, const std::wstring& shaderFilename);
    ~FontShader() = default;

    // Sets shader parameters and renders the text geometry.
    void Render(ID3D11DeviceContext* deviceContext, int indexCount, DirectX::XMMATRIX worldMatrix,
        DirectX::XMMATRIX viewMatrix, DirectX::XMMATRIX projectionMatrix,
        ID3D11ShaderResourceView* texture, DirectX::XMFLOAT4 pixelColor);

private:
    void SetShaderParameters(ID3D11DeviceContext* deviceContext, DirectX::XMMATRIX worldMatrix,
        DirectX::XMMATRIX viewMatrix, DirectX::XMMATRIX projectionMatrix,
        ID3D11ShaderResourceView* texture, DirectX::XMFLOAT4 pixelColor);

    void RenderShader(ID3D11DeviceContext* deviceContext, int indexCount);
    void OutputShaderErrorMessage(ID3D10Blob* errorMessage, HWND hwnd, const std::wstring& shaderFilename);

private:
    Microsoft::WRL::ComPtr<ID3D11VertexShader> m_vertexShader;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> m_pixelShader;
    Microsoft::WRL::ComPtr<ID3D11InputLayout> m_layout;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_matrixBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_pixelBuffer; // Buffer for pixel color
    Microsoft::WRL::ComPtr<ID3D11SamplerState> m_sampleState;
};