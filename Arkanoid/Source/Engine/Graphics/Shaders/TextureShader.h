////////////////////////////////////////////////////////////////////////////////
// Filename: TextureShader.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <d3d11.h>
#include <d3dcompiler.h>
#include <directxmath.h>
#include <wrl/client.h>
#include <string>

class TextureShader
{
private:
    // Constant buffer structure for matrices. Must match the one in the vertex shader.
    struct MatrixBufferType
    {
        DirectX::XMMATRIX world;
        DirectX::XMMATRIX view;
        DirectX::XMMATRIX projection;
    };

public:
    // Constructor compiles and creates the shaders and related D3D objects.
    TextureShader(ID3D11Device* device, HWND hwnd, const std::wstring& shaderFilename);
    ~TextureShader() = default;

    // Sets shader parameters and renders the model.
    void Render(ID3D11DeviceContext* deviceContext, int indexCount, DirectX::XMMATRIX worldMatrix,
        DirectX::XMMATRIX viewMatrix, DirectX::XMMATRIX projectionMatrix, ID3D11ShaderResourceView* texture);

private:
    // Private helper to set the shader parameters before rendering.
    void SetShaderParameters(ID3D11DeviceContext* deviceContext, DirectX::XMMATRIX worldMatrix,
        DirectX::XMMATRIX viewMatrix, DirectX::XMMATRIX projectionMatrix, ID3D11ShaderResourceView* texture);

    // Private helper to perform the actual rendering call.
    void RenderShader(ID3D11DeviceContext* deviceContext, int indexCount);

    // Private helper to handle shader compilation error messages.
    void OutputShaderErrorMessage(ID3D10Blob* errorMessage, HWND hwnd, const std::wstring& shaderFilename);

private:
    Microsoft::WRL::ComPtr<ID3D11VertexShader> m_vertexShader;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> m_pixelShader;
    Microsoft::WRL::ComPtr<ID3D11InputLayout> m_layout;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_matrixBuffer;
    Microsoft::WRL::ComPtr<ID3D11SamplerState> m_sampleState;
};