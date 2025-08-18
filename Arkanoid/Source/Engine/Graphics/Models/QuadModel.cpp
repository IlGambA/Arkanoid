////////////////////////////////////////////////////////////////////////////////
// Filename: QuadModel.cpp
////////////////////////////////////////////////////////////////////////////////
#include "QuadModel.h"
#include <stdexcept>

using namespace DirectX;

// Helper macro for HRESULT checking.
#define HR(hr, msg) if(FAILED(hr)) { throw std::runtime_error(msg); }

QuadModel::QuadModel(ID3D11Device* device)
{
    // Create a 1x1 quad centered at the origin.
    // The GameObject's world matrix will scale and translate it.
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

void QuadModel::Render(ID3D11DeviceContext* deviceContext)
{
    UINT stride = sizeof(VertexType);
    UINT offset = 0;
    deviceContext->IASetVertexBuffers(0, 1, m_vertexBuffer.GetAddressOf(), &stride, &offset);
    deviceContext->IASetIndexBuffer(m_indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
    deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}