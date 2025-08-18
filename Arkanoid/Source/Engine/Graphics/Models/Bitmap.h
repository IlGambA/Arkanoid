////////////////////////////////////////////////////////////////////////////////
// Filename: Bitmap.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include "../Resources/Texture.h"
#include <directxmath.h>
#include <memory>
#include <wrl/client.h>

class Bitmap
{
private:
    // Vertex structure for the bitmap quad.
    struct VertexType
    {
        DirectX::XMFLOAT3 position;
        DirectX::XMFLOAT2 texture;
    };

public:
    // Constructor initializes the bitmap, its buffers, and loads the texture.
    Bitmap(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int screenWidth, int screenHeight, const std::string& textureFilename, int renderX, int renderY);
    ~Bitmap() = default; // All resources are managed by smart pointers.

    // Renders the bitmap to the screen.
    void Render(ID3D11DeviceContext* deviceContext);

    // Getters
    int GetIndexCount() const { return m_indexCount; }
    ID3D11ShaderResourceView* GetTexture() const { return m_texture->GetTexture(); }

    // Allows changing the bitmap's position after creation.
    void SetRenderLocation(int x, int y);

private:
    // Private helpers for initialization and rendering.
    void InitializeBuffers(ID3D11Device* device);
    bool UpdateBuffers(ID3D11DeviceContext* deviceContext);
    void RenderBuffers(ID3D11DeviceContext* deviceContext);

private:
    // Smart pointers for automatic resource management.
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_vertexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_indexBuffer;
    std::unique_ptr<Texture> m_texture;

    // Bitmap properties.
    int m_screenWidth, m_screenHeight;
    int m_bitmapWidth, m_bitmapHeight;
    int m_renderX, m_renderY;

    // Cache previous position to avoid unnecessary buffer updates.
    int m_prevPosX, m_prevPosY;

    // Vertex and index counts are constant for a quad.
    const int m_vertexCount = 6;
    const int m_indexCount = 6;
};