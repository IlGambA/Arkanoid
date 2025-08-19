////////////////////////////////////////////////////////////////////////////////
// Filename: Font.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Font.h"
#include "Texture.h"
#include <fstream>
#include <stdexcept>

using namespace DirectX;

Font::Font(ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::string& fontFilename, const std::string& textureFilename)
{
    // NOTE: In a real game, you might want a more flexible way to define font properties.
    m_fontHeight = 32.0f;
    m_spaceSize = 3;

    // Load the font data and the font texture.
    LoadFontData(fontFilename);
    std::wstring wTextureFilename(textureFilename.begin(), textureFilename.end());
    m_texture = std::make_unique<Texture>(device, deviceContext, wTextureFilename);
}

void Font::LoadFontData(const std::string& filename)
{
    std::ifstream fin(filename);
    if (!fin)
    {
        throw std::runtime_error("Could not open font data file: " + filename);
    }

    // The font data file contains information for 95 printable ASCII characters.
    m_fontData.resize(95);
    char temp;

    // Read in the 95 used ascii characters for text.
    for (int i = 0; i < 95; i++)
    {
        fin.get(temp);
        while (temp != ' ') { fin.get(temp); }
        fin.get(temp);
        while (temp != ' ') { fin.get(temp); }

        fin >> m_fontData[i].left >> m_fontData[i].right >> m_fontData[i].size;
    }
}

void Font::BuildVertexArray(std::vector<VertexType>& vertices, const std::string& sentence, float drawX, float drawY)
{
    // Clear the vertex array before building it.
    vertices.clear();
    // Reserve space to avoid multiple reallocations. Each character is a quad (6 vertices).
    vertices.reserve(sentence.length() * 6);

    // Draw each letter onto a quad.
    for (char character : sentence)
    {
        int letter = static_cast<int>(character) - 32;

        // If the character is a space, just advance the draw position.
        if (letter == 0)
        {
            drawX += m_spaceSize;
        }
        else
        {
            // Get the character data.
            const auto& charData = m_fontData[letter];
            float charWidth = static_cast<float>(charData.size);

            // First triangle in quad.
            vertices.emplace_back(XMFLOAT3(drawX, drawY, 0.0f), XMFLOAT2(charData.left, 0.0f)); // Top-left
            vertices.emplace_back(XMFLOAT3(drawX + charWidth, drawY - m_fontHeight, 0.0f), XMFLOAT2(charData.right, 1.0f)); // Bottom-right
            vertices.emplace_back(XMFLOAT3(drawX, drawY - m_fontHeight, 0.0f), XMFLOAT2(charData.left, 1.0f)); // Bottom-left

            // Second triangle in quad.
            vertices.emplace_back(XMFLOAT3(drawX, drawY, 0.0f), XMFLOAT2(charData.left, 0.0f)); // Top-left
            vertices.emplace_back(XMFLOAT3(drawX + charWidth, drawY, 0.0f), XMFLOAT2(charData.right, 0.0f)); // Top-right
            vertices.emplace_back(XMFLOAT3(drawX + charWidth, drawY - m_fontHeight, 0.0f), XMFLOAT2(charData.right, 1.0f)); // Bottom-right

            // Update the x location for the next character.
            drawX += charWidth + 1.0f;
        }
    }
}

float Font::GetSentenceWidth(const std::string& sentence) const
{
    float totalWidth = 0.0f;

    for (char character : sentence)
    {
        int letter = static_cast<int>(character) - 32;

        // Check for valid character index
        if (letter < 0 || letter >= m_fontData.size())
        {
            continue; // Skip invalid characters
        }

        if (letter == 0) // space
        {
            totalWidth += m_spaceSize;
        }
        else
        {
            // Add the character's width plus a 1-pixel gap
            totalWidth += m_fontData[letter].size + 1.0f;
        }
    }

    return totalWidth;
}
