////////////////////////////////////////////////////////////////////////////////
// Filename: Font.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Font.h"
#include "Texture.h"
#include <fstream>
#include <stdexcept>
#include <sstream>

using namespace DirectX;

Font::Font(ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::string& fontFilename, const std::string& textureFilename)
{
    // Load the font data and the font texture.
    LoadFontData(fontFilename);
    std::wstring wTextureFilename(textureFilename.begin(), textureFilename.end());
    m_texture = std::make_unique<Texture>(device, deviceContext, wTextureFilename);
}

void Font::LoadFontData(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file)
    {
        throw std::runtime_error("Could not open font data file: " + filename);
    }

    std::string line;
    std::string temp;

    // Parse each line of the file
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        ss >> temp; // Read the first word (e.g., "common", "char")

        if (temp == "common")
        {
            // Parse the common line: common lineHeight=32 base=26 scaleW=256 scaleH=256 ...
            std::string prop;
            ss >> prop; // lineHeight=...
            m_lineHeight = std::stof(prop.substr(prop.find('=') + 1));

            ss >> prop; // base=... (we can ignore this for now)

            ss >> prop; // scaleW=...
            m_textureWidth = std::stof(prop.substr(prop.find('=') + 1));

            ss >> prop; // scaleH=...
            m_textureHeight = std::stof(prop.substr(prop.find('=') + 1));
        }
        else if (temp == "char")
        {
            // Parse a character line: char id=32 x=0 y=0 width=0 ...
            int id = 0;
            float x = 0, y = 0, width = 0, height = 0;
            float xoffset = 0, yoffset = 0, xadvance = 0;

            std::string prop;
            while (ss >> prop)
            {
                size_t eqPos = prop.find('=');
                std::string key = prop.substr(0, eqPos);
                float value = std::stof(prop.substr(eqPos + 1));

                if (key == "id") id = static_cast<int>(value);
                else if (key == "x") x = value;
                else if (key == "y") y = value;
                else if (key == "width") width = value;
                else if (key == "height") height = value;
                else if (key == "xoffset") xoffset = value;
                else if (key == "yoffset") yoffset = value;
                else if (key == "xadvance") xadvance = value;
            }

            // Convert pixel coordinates to UV coordinates (0.0 to 1.0)
            CharDescriptor desc;
            desc.u1 = x / m_textureWidth;
            desc.v1 = y / m_textureHeight;
            desc.u2 = (x + width) / m_textureWidth;
            desc.v2 = (y + height) / m_textureHeight;

            desc.width = width;
            desc.height = height;
            desc.xoffset = xoffset;
            desc.yoffset = yoffset;
            desc.xadvance = xadvance;

            // Store the descriptor in our map
            m_charMap[id] = desc;
        }
    }
}

void Font::BuildVertexArray(std::vector<VertexType>& vertices, const std::string& sentence, float drawX, float drawY)
{
    vertices.clear();
    vertices.reserve(sentence.length() * 6);

    // The 'pen' position
    float currentX = drawX;
    float currentY = drawY;

    for (char character : sentence)
    {
        int id = static_cast<int>(character);

        // Find the character descriptor
        auto it = m_charMap.find(id);
        if (it == m_charMap.end())
        {
            continue; // Character not in font, skip it
        }
        const CharDescriptor& desc = it->second;

        // Calculate the quad's position on screen
        float left = currentX + desc.xoffset;
        float top = currentY - desc.yoffset; // Y is inverted in our rendering space
        float right = left + desc.width;
        float bottom = top - desc.height;

        // Add the 6 vertices for the quad
        vertices.emplace_back(XMFLOAT3(left, top, 0.0f), XMFLOAT2(desc.u1, desc.v1));       // Top-left
        vertices.emplace_back(XMFLOAT3(right, bottom, 0.0f), XMFLOAT2(desc.u2, desc.v2));   // Bottom-right
        vertices.emplace_back(XMFLOAT3(left, bottom, 0.0f), XMFLOAT2(desc.u1, desc.v2));    // Bottom-left

        vertices.emplace_back(XMFLOAT3(left, top, 0.0f), XMFLOAT2(desc.u1, desc.v1));       // Top-left
        vertices.emplace_back(XMFLOAT3(right, top, 0.0f), XMFLOAT2(desc.u2, desc.v1));      // Top-right
        vertices.emplace_back(XMFLOAT3(right, bottom, 0.0f), XMFLOAT2(desc.u2, desc.v2));   // Bottom-right

        // Advance the pen position
        currentX += desc.xadvance;
    }
}

float Font::GetSentenceWidth(const std::string& sentence) const
{
    float totalWidth = 0.0f;
    for (char character : sentence)
    {
        auto it = m_charMap.find(static_cast<int>(character));
        if (it != m_charMap.end())
        {
            totalWidth += it->second.xadvance;
        }
    }
    return totalWidth;
}
