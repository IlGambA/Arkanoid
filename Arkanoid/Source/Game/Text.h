////////////////////////////////////////////////////////////////////////////////
// Filename: Text.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include "../Engine/Graphics/Resources/Font.h"
#include <string>

class Text
{
public:
    enum class Alignment
    {
        TopLeft,
        Center
    };

    // Constructor initializes the text object and its buffers.
    Text(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int maxLength, Font* font, const std::string& initialText, float posX, float posY, Alignment alignment, DirectX::XMFLOAT3 color);
    ~Text() = default;

    // Renders the text by setting the buffers to the input assembler.
    void Render(ID3D11DeviceContext* deviceContext);

    // Updates the text content, color, and position.
    void UpdateText(ID3D11DeviceContext* deviceContext, Font* font, const std::string& text);
    void UpdateTextColor(DirectX::XMFLOAT3 newColor);

    // Getters
    int GetIndexCount() const { return m_indexCount; }
    DirectX::XMFLOAT4 GetPixelColor() const { return m_pixelColor; }

private:
    // Private helper to initialize the D3D buffers.
    void InitializeBuffers(ID3D11Device* device);
    void UpdateText(ID3D11DeviceContext* deviceContext, Font* font, const std::string& text, float posX, float posY, Alignment alignment, DirectX::XMFLOAT3 color);

private:
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_vertexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_indexBuffer;

    int m_maxLength;
    int m_vertexCount, m_indexCount;
    DirectX::XMFLOAT4 m_pixelColor;
    
    std::string m_text;
    DirectX::XMFLOAT2 m_position;
    Alignment m_alignment;
    DirectX::XMFLOAT3 m_color;
};