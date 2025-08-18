////////////////////////////////////////////////////////////////////////////////
// Filename: Bitmap.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Bitmap.h"
#include <vector>
#include <stdexcept>

using namespace DirectX;

Bitmap::Bitmap(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int screenWidth, int screenHeight, const std::string& textureFilename, int renderX, int renderY)
    : 
    m_screenWidth{ screenWidth }, m_screenHeight{ screenHeight },
    m_renderX{ renderX }, m_renderY{ renderY },
    m_prevPosX{ -1 }, m_prevPosY{ -1 } // Initialize previous position to force first update.
{
    // Create and initialize the texture object.
    m_texture = std::make_unique<Texture>(device, deviceContext, textureFilename);

    // Get the dimensions of the texture to use for the bitmap size.
    m_bitmapWidth = m_texture->GetWidth();
    m_bitmapHeight = m_texture->GetHeight();

    // Initialize the vertex and index buffers.
    InitializeBuffers(device);
}

void Bitmap::Render(ID3D11DeviceContext* deviceContext)
{
    // Update the vertex buffer with the bitmap's current position if it has changed.
    UpdateBuffers(deviceContext);

    // Put the vertex and index buffers on the graphics pipeline to prepare them for drawing.
    RenderBuffers(deviceContext);
}

void Bitmap::SetRenderLocation(int x, int y)
{
    m_renderX = x;
    m_renderY = y;
}

void Bitmap::InitializeBuffers(ID3D11Device* device)
{
    HRESULT result;
    // Set up the description of the dynamic vertex buffer.
    D3D11_BUFFER_DESC vertexBufferDesc{};
    vertexBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    vertexBufferDesc.ByteWidth = sizeof(VertexType) * m_vertexCount;
    vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vertexBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    // Create the vertex buffer. No initial data is needed as it's dynamic.
    result = device->CreateBuffer(&vertexBufferDesc, nullptr, m_vertexBuffer.GetAddressOf());
    if (FAILED(result))throw std::runtime_error("CreateBuffer Error in Bitmap Class");
    
    // Create a temporary vector for the indices.
    std::vector<unsigned long> indices(m_indexCount);
    for (int i = 0; i < m_indexCount; ++i)
    {
        indices[i] = i;
    }

    // Set up the description of the static index buffer.
    D3D11_BUFFER_DESC indexBufferDesc{};
    indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufferDesc.ByteWidth = sizeof(unsigned long) * m_indexCount;
    indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    indexBufferDesc.CPUAccessFlags = 0;

    D3D11_SUBRESOURCE_DATA indexData{};
    indexData.pSysMem = indices.data();

    // Create the index buffer.
    result = device->CreateBuffer(&indexBufferDesc, &indexData, m_indexBuffer.GetAddressOf());
    if (FAILED(result))throw std::runtime_error("CreateBuffer Error in Bitmap Class");
}

bool Bitmap::UpdateBuffers(ID3D11DeviceContext* deviceContext)
{
    HRESULT result;
    // If the position hasn't changed, no need to update the buffer.
    if (m_prevPosX == m_renderX && m_prevPosY == m_renderY)
    {
        return true;
    }

    // Update the cached position.
    m_prevPosX = m_renderX;
    m_prevPosY = m_renderY;

    // Calculate the screen coordinates of the bitmap quad.
    float left = static_cast<float>((m_screenWidth / 2) * -1) + static_cast<float>(m_renderX);
    float right = left + static_cast<float>(m_bitmapWidth);
    float top = static_cast<float>(m_screenHeight / 2) - static_cast<float>(m_renderY);
    float bottom = top - static_cast<float>(m_bitmapHeight);

    // Create a temporary vertex vector to hold the new geometry.
    std::vector<VertexType> vertices(m_vertexCount);

    // First triangle.
    vertices[0] = { XMFLOAT3(left, top, 0.0f), XMFLOAT2(0.0f, 0.0f) };    // Top-left
    vertices[1] = { XMFLOAT3(right, bottom, 0.0f), XMFLOAT2(1.0f, 1.0f) }; // Bottom-right
    vertices[2] = { XMFLOAT3(left, bottom, 0.0f), XMFLOAT2(0.0f, 1.0f) };  // Bottom-left

    // Second triangle.
    vertices[3] = { XMFLOAT3(left, top, 0.0f), XMFLOAT2(0.0f, 0.0f) };    // Top-left
    vertices[4] = { XMFLOAT3(right, top, 0.0f), XMFLOAT2(1.0f, 0.0f) };    // Top-right
    vertices[5] = { XMFLOAT3(right, bottom, 0.0f), XMFLOAT2(1.0f, 1.0f) }; // Bottom-right

    // Lock the vertex buffer so it can be written to.
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    result = deviceContext->Map(m_vertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(result))throw std::runtime_error("deviceContext->Map() Error in Bitmap Class");
    // Copy the new vertex data into the buffer.
    memcpy(mappedResource.pData, vertices.data(), sizeof(VertexType) * m_vertexCount);

    // Unlock the vertex buffer.
    deviceContext->Unmap(m_vertexBuffer.Get(), 0);

    return true;
}

void Bitmap::RenderBuffers(ID3D11DeviceContext* deviceContext)
{
    unsigned int stride = sizeof(VertexType);
    unsigned int offset = 0;

    // Set the vertex buffer as active in the input assembler.
    deviceContext->IASetVertexBuffers(0, 1, m_vertexBuffer.GetAddressOf(), &stride, &offset);

    // Set the index buffer as active.
    deviceContext->IASetIndexBuffer(m_indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

    // Set the primitive topology for rendering (a list of triangles).
    deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}