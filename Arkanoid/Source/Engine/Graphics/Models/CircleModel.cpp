////////////////////////////////////////////////////////////////////////////////
// Filename: CircleModel.cpp
////////////////////////////////////////////////////////////////////////////////
#include "CircleModel.h"
#include <stdexcept>

using namespace DirectX;

// Helper macro for HRESULT checking.
#define HR(hr, msg) if(FAILED(hr)) { throw std::runtime_error(msg); }

CircleModel::CircleModel(ID3D11Device* device) : BaseModel()
{
    m_segmentCount = 32;
    m_vertexCount = m_segmentCount + 1;
    m_indexCount = m_segmentCount * 3;

    std::vector<VertexType> vertices(m_vertexCount);
    std::vector<unsigned long> indices(m_indexCount);

    vertices[0].position = XMFLOAT3(0.0f, 0.0f, 0.0f);
    vertices[0].texCoord = XMFLOAT2(0.5f, 0.5f);

    const float radius = 0.5f;
    const float angleStep = 2.0f * XM_PI / static_cast<float>(m_segmentCount);

    for (int i = 0; i < m_segmentCount; ++i)
    {
        float currentAngle = static_cast<float>(i) * angleStep;
        float x = radius * cosf(currentAngle);
        float y = radius * sinf(currentAngle);

        vertices[i + 1].position = XMFLOAT3(x, y, 0.0f);
        vertices[i + 1].texCoord = XMFLOAT2((x / radius / 2.0f) + 0.5f, (-y / radius / 2.0f) + 0.5f);
    }

    // CLOCKWISE index
    for (int i = 0; i < m_segmentCount; ++i)
    {
        indices[i * 3 + 0] = 0;
        indices[i * 3 + 1] = (i + 1) % m_segmentCount + 1;
        indices[i * 3 + 2] = i + 1;
    }

    // Create vertex buffer
    D3D11_BUFFER_DESC vertexBufferDesc = {};
    vertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    vertexBufferDesc.ByteWidth = sizeof(VertexType) * m_vertexCount;
    vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA vertexData = { vertices.data(), 0, 0 };
    HR(device->CreateBuffer(&vertexBufferDesc, &vertexData, m_vertexBuffer.GetAddressOf()), "Failed to create vertex buffer for CircleModel.");
    
    // Create index buffer
    D3D11_BUFFER_DESC indexBufferDesc = {};
    indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufferDesc.ByteWidth = sizeof(unsigned long) * m_indexCount;
    indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    D3D11_SUBRESOURCE_DATA indexData = { indices.data(), 0, 0 };
    HR(device->CreateBuffer(&indexBufferDesc, &indexData, m_indexBuffer.GetAddressOf()), "Failed to create index buffer for CircleModel.");

}