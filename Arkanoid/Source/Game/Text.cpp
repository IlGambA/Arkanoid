////////////////////////////////////////////////////////////////////////////////
// Filename: Text.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Text.h"
#include <vector>
#include <stdexcept>
#include "GameConfig.h"

using namespace DirectX;

Text::Text(ID3D11Device* device, ID3D11DeviceContext * deviceContext, int maxLength, Font* font, const std::string& initialText, float posX, float posY, Alignment alignment, XMFLOAT3 color)
    : 
    m_maxLength{ maxLength },
    m_vertexCount{ 0 },
    m_indexCount{ 0 },
    m_text{ initialText },
    m_position{ posX,posY },
    m_alignment{ alignment },
    m_color{ color }
{
    // Calculate vertex and index counts based on max length. Each character is a quad (6 vertices).
    m_vertexCount = 6 * m_maxLength;
    m_indexCount = m_vertexCount;

    // Create the vertex and index buffers.
    InitializeBuffers(device);

    // Set the initial text, position, and color.
    UpdateText(deviceContext, font, m_text, m_position.x, m_position.y, m_alignment, m_color);
}

void Text::InitializeBuffers(ID3D11Device* device)
{
    HRESULT result;
    // Create a temporary vector for indices.
    std::vector<unsigned long> indices(m_indexCount);
    for (int i = 0; i < m_indexCount; i++)
    {
        indices[i] = i;
    }

    // Set up the description of the dynamic vertex buffer.
    D3D11_BUFFER_DESC vertexBufferDesc{};
    vertexBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    vertexBufferDesc.ByteWidth = sizeof(Font::VertexType) * m_vertexCount;
    vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vertexBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    // Create the vertex buffer.
    result = device->CreateBuffer(&vertexBufferDesc, nullptr, m_vertexBuffer.GetAddressOf());
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in Text Class"); }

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
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in Text Class"); }
}

void Text::UpdateText(ID3D11DeviceContext* deviceContext, Font* font, const std::string& text, float posX, float posY, Alignment alignment, XMFLOAT3 color)
{
    HRESULT result;
    if (text.length() > m_maxLength)
    {
        throw std::runtime_error("Text length exceeds maximum length.");
    }

    // Store the color of the sentence.
    m_pixelColor = XMFLOAT4(color.x, color.y, color.z, 1.0f);

    // Calculate text size in pixels
    float textWidth = font->GetSentenceWidth(text);
    float textHeight = static_cast<float>(font->GetFontHeight());

    // Calculate offset based on alignment
    float offsetX = 0.0f;
    float offsetY = 0.0f;

    switch (alignment)
    {
    case Alignment::Center:
        offsetX = -textWidth / 2.0f;
        offsetY = textHeight / 2.0f;
        break;
    case Alignment::TopLeft:
    default:
        break;
    }

    // Calculate the final coordinates of the drawing in virtual space
    float drawX = posX + offsetX;
    float drawY = posY + offsetY;

    // Converts virtual world coordinates to rendering coordinates (-W/2, +W/2)
    float finalDrawX = drawX;
    float finalDrawY = drawY;

    // Use the Font class to build the vertex array.
    std::vector<Font::VertexType> vertices;
    font->BuildVertexArray(vertices, text, drawX, drawY);

    // Lock the vertex buffer so it can be written to.
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    result = deviceContext->Map(m_vertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(result)) { throw std::runtime_error("DirectX Error in Text Class"); }
    // Get a pointer to the data in the vertex buffer.
    Font::VertexType* verticesPtr = static_cast<Font::VertexType*>(mappedResource.pData);

    // Copy the data into the vertex buffer.
    memcpy(verticesPtr, vertices.data(), sizeof(Font::VertexType) * vertices.size());

    // Unlock the vertex buffer.
    deviceContext->Unmap(m_vertexBuffer.Get(), 0);

    // Update index count based on actual text length
    m_indexCount = static_cast<int>(vertices.size());
}

void Text::Render(ID3D11DeviceContext* deviceContext)
{
    unsigned int stride = sizeof(Font::VertexType);
    unsigned int offset = 0;

    // Set the vertex buffer to active in the input assembler.
    deviceContext->IASetVertexBuffers(0, 1, m_vertexBuffer.GetAddressOf(), &stride, &offset);

    // Set the index buffer to active.
    deviceContext->IASetIndexBuffer(m_indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

    // Set the primitive topology.
    deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

void Text::UpdateText(ID3D11DeviceContext* deviceContext, Font* font, const std::string& text)
{
    if (text == m_text) return;
    m_text = text;
    UpdateText(deviceContext, font, m_text, m_position.x,m_position.y, m_alignment, m_color);
}

void Text::UpdateTextColor(DirectX::XMFLOAT3 newColor)
{
    m_pixelColor = { newColor.x, newColor.y, newColor.z, 1.0f };
}
