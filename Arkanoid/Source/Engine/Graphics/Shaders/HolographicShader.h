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
        DirectX::XMMATRIX world;
        DirectX::XMMATRIX view;
        DirectX::XMMATRIX projection;
    };

    // This structure must exactly match the cbuffer in the pixel shader.
    // It is padded to ensure its size is a multiple of 16 bytes for GPU alignment.
    struct HologramBufferType
    {
        float totalTime;        
        float dissolveThreshold;
        DirectX::XMFLOAT2 padding2;
        DirectX::XMFLOAT4 neonColor;
    };
    // Total size: 4 (totalTime) + 4 (dissolveThreshold) + 8 (padding2) + 16 (neonColor) = 32 bytes.

public:

    HolographicShader(ID3D11Device* device, HWND hwnd, const std::wstring& shaderFilename);
    ~HolographicShader() = default;

    void Render(
        ID3D11DeviceContext* context,
        int indexCount,
        DirectX::XMMATRIX world,
        DirectX::XMMATRIX view,
        DirectX::XMMATRIX projection,
        ID3D11ShaderResourceView* circuitTexture,
        ID3D11ShaderResourceView* noiseTexture,
        float time,
        float dissolveThreshold,
        DirectX::XMFLOAT4 color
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