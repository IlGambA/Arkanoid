////////////////////////////////////////////////////////////////////////////////
// Filename: BaseModel.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <d3d11.h>
#include <directxmath.h>
#include <wrl/client.h>
#include <vector>

class BaseModel
{
public:
    // The vertex structure must be compatible with BOTH shaders.
    // It includes position and texture coordinates. The ColorShader will simply ignore the texcoord.
    struct VertexType
    {
        DirectX::XMFLOAT3 position;
        DirectX::XMFLOAT2 texCoord;
    };


    ~BaseModel() = default;

    // Sets the vertex and index buffers on the input assembler.
    void Render(ID3D11DeviceContext* deviceContext);
    
    int GetIndexCount() const;
    ID3D11Buffer* GetVertexBuffer() const { return m_vertexBuffer.Get(); }
    ID3D11Buffer* GetIndexBuffer() const { return m_indexBuffer.Get(); }  
protected:
    BaseModel();
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_vertexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_indexBuffer;
    int m_vertexCount;
    int m_indexCount;
};