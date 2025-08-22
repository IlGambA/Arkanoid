////////////////////////////////////////////////////////////////////////////////
// Filename: HolographicShader.h
////////////////////////////////////////////////////////////////////////////////
#pragma once
#include <d3d11.h>
#include <directxmath.h>
#include <wrl/client.h>
#include <string>

class HolographicShader
{
private:
    // This structure must exactly match the cbuffer in the vertex shader.
    struct MatrixBufferType
    {
        DirectX::XMMATRIX viewMatrix;
        DirectX::XMMATRIX projectionMatrix;
    };

    // This structure must exactly match the cbuffer in the pixel shader.
    // It is padded to ensure its size is a multiple of 16 bytes for GPU alignment.
    struct HologramBufferType
    {
        float totalTime;
        DirectX::XMFLOAT3 padding;
    };

public:

    HolographicShader(ID3D11Device* device, HWND hwnd, const std::wstring& shaderFilename);
    ~HolographicShader() = default;

    void RenderInstanced(
        ID3D11DeviceContext* context,
        int indexCount,
        int instanceCount,
        DirectX::XMMATRIX view,
        DirectX::XMMATRIX projection,
        ID3D11ShaderResourceView* circuitTexture,
        ID3D11ShaderResourceView* noiseTexture,
        float time
    );

private:
    void OutputShaderErrorMessage(ID3D10Blob* errorMessage, HWND hwnd, const std::wstring& shaderFilename);

private:
    Microsoft::WRL::ComPtr<ID3D11VertexShader> m_vertexShader;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> m_pixelShader;
    Microsoft::WRL::ComPtr<ID3D11InputLayout> m_layout;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_matrixBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_hologramBuffer;
    Microsoft::WRL::ComPtr<ID3D11SamplerState> m_samplerState;
};