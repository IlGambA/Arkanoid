////////////////////////////////////////////////////////////////////////////////
// Filename: BaseModel.cpp
////////////////////////////////////////////////////////////////////////////////
#include "BaseModel.h"
#include <stdexcept>

using namespace DirectX;

void BaseModel::Render(ID3D11DeviceContext* deviceContext)
{
    if (!m_vertexBuffer || !m_indexBuffer) return;

    UINT stride = sizeof(VertexType);
    UINT offset = 0;
    deviceContext->IASetVertexBuffers(0, 1, m_vertexBuffer.GetAddressOf(), &stride, &offset);
    deviceContext->IASetIndexBuffer(m_indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
    deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

int BaseModel::GetIndexCount() const
{
    return m_indexCount;
}

BaseModel::BaseModel() :
    m_vertexBuffer{ nullptr },
    m_indexBuffer{ nullptr },
    m_vertexCount{ 0 },
    m_indexCount{ 0 }
{
}
