////////////////////////////////////////////////////////////////////////////////
// Filename: Texture.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <d3d11.h>
#include <wrl/client.h>
#include <string>
#include <vector>

#pragma comment(lib, "windowscodecs.lib")

class Texture
{
private:
    // Targa file header structure.
#pragma pack(push, 1)
    struct TargaHeader
    {
        unsigned char data1[12];
        unsigned short width;
        unsigned short height;
        unsigned char bpp;
        unsigned char data2;
    };
#pragma pack(pop)

public:
    // Constructor loads the texture and throws an exception on failure.
    Texture(ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::wstring& filename);
    ~Texture() = default; // ComPtr and vector handle cleanup automatically.

    // Getter for the shader resource view.
    ID3D11ShaderResourceView* GetTexture() const { return m_textureView.Get(); }

    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }

private:
    // Private helper to load a 32-bit Targa file.
    void LoadTarga32Bit(const std::string& filename, std::vector<unsigned char>& targaData);

private:
    // Smart pointers for automatic resource management.
    Microsoft::WRL::ComPtr<ID3D11Texture2D> m_texture;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_textureView;

    // Image dimensions.
    int m_width = 0;
    int m_height = 0;
};