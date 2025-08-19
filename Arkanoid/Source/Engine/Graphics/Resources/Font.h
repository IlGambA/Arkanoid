////////////////////////////////////////////////////////////////////////////////
// Filename: Font.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include "Texture.h"
#include <directxmath.h>
#include <memory>
#include <vector>
#include <map>
#include <string>

class Font
{
public:
    // Vertex structure for text rendering.
    struct VertexType
    {
        DirectX::XMFLOAT3 position;
        DirectX::XMFLOAT2 texture;
    };

private:
    struct CharDescriptor
    {
        // UV coordinates on the texture
        float u1, v1; // Top-left
        float u2, v2; // Bottom-right

        // Size of the character quad
        float width, height;

        // Positioning offsets
        float xoffset, yoffset;
        float xadvance;
    };

public:
    // Constructor loads font data and texture.
    Font(ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::string& fontFilename, const std::string& textureFilename);
    ~Font() = default;

    // Getters
    ID3D11ShaderResourceView* GetTexture() const { return m_texture->GetTexture(); }
    int GetFontHeight() const { return static_cast<int>(m_lineHeight); }

    // Builds a vertex array for a given sentence.
    void BuildVertexArray(std::vector<VertexType>& vertices, const std::string& sentence, float drawX, float drawY);
    
    // Calculates the total pixel width of a sentence.
    float GetSentenceWidth(const std::string& sentence) const;

private:
    // Private helper to load the font layout data from a file.
    void LoadFontData(const std::string& filename);

private:

    std::map<int, CharDescriptor> m_charMap;
    std::unique_ptr<Texture> m_texture;

    float m_textureWidth;
    float m_textureHeight;
    float m_lineHeight;

};