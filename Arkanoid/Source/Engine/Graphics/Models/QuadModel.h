////////////////////////////////////////////////////////////////////////////////
// Filename: QuadModel.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <d3d11.h>
#include <directxmath.h>
#include <wrl/client.h>
#include <vector>

class QuadModel
{
public:
    // The vertex structure must be compatible with BOTH shaders.
    // It includes position and texture coordinates. The ColorShader will simply ignore the texcoord.
    struct VertexType
    {
        DirectX::XMFLOAT3 position;
        DirectX::XMFLOAT2 texCoord;
    };

public:
    QuadModel(ID3D11Device* device);
    ~QuadModel() = default;

    // Sets the vertex and index buffers on the input assembler.
    void Render(ID3D11DeviceContext* deviceContext);
    int GetIndexCount() const { return 6; }

private:
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_vertexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_indexBuffer;
};