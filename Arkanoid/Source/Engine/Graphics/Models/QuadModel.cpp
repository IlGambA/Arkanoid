////////////////////////////////////////////////////////////////////////////////
// Filename: QuadModel.cpp
////////////////////////////////////////////////////////////////////////////////
#include "QuadModel.h"
#include <stdexcept>

using namespace DirectX;

// Helper macro for HRESULT checking.
#define HR(hr, msg) if(FAILED(hr)) { throw std::runtime_error(msg); }

QuadModel::QuadModel(ID3D11Device* device) : BaseModel()
{
    m_vertexCount = 4;
    m_indexCount = 6;

    std::vector<VertexType> vertices =
    {
        { XMFLOAT3(-0.5f,  0.5f, 0.0f), XMFLOAT2(0.0f, 0.0f) }, // Top-left
        { XMFLOAT3(0.5f,  0.5f, 0.0f), XMFLOAT2(1.0f, 0.0f) }, // Top-right
        { XMFLOAT3(-0.5f, -0.5f, 0.0f), XMFLOAT2(0.0f, 1.0f) }, // Bottom-left
        { XMFLOAT3(0.5f, -0.5f, 0.0f), XMFLOAT2(1.0f, 1.0f) }  // Bottom-right
    };

    std::vector<unsigned long> indices = { 0, 1, 2, 2, 1, 3 };

    // Create vertex buffer
    D3D11_BUFFER_DESC vertexBufferDesc{};
    vertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    vertexBufferDesc.ByteWidth = sizeof(VertexType) * static_cast<UINT>(vertices.size());
    vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vertexData{};
    vertexData.pSysMem = vertices.data();
    HR(device->CreateBuffer(&vertexBufferDesc, &vertexData, m_vertexBuffer.GetAddressOf()), "Failed to create vertex buffer for QuadModel.");

    // Create index buffer
    D3D11_BUFFER_DESC indexBufferDesc{};
    indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufferDesc.ByteWidth = sizeof(unsigned long) * static_cast<UINT>(indices.size());
    indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA indexData{};
    indexData.pSysMem = indices.data();
    HR(device->CreateBuffer(&indexBufferDesc, &indexData, m_indexBuffer.GetAddressOf()), "Failed to create index buffer for QuadModel.");
}