////////////////////////////////////////////////////////////////////////////////
// Filename: GameObject.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <memory>
#include <string>
#include <directxmath.h>
#include <d3d11.h>

// Forward declarations
class QuadModel;
class Texture;
class D3D11Renderer;
class TextureShader;
class ColorShader;
class InputManager;

class GameObject
{
public:
    // Constructor for TEXTURED objects
    GameObject(
        std::shared_ptr<QuadModel> model,
        ID3D11Device* device,
        ID3D11DeviceContext* deviceContext,
        const std::string& textureFilename,
        DirectX::XMFLOAT2 position = { 0.0f, 0.0f },
        DirectX::XMFLOAT2 size = { 100.0f, 100.0f }
    );

    // Constructor for COLORED objects
    GameObject(
        std::shared_ptr<QuadModel> model,
        DirectX::XMFLOAT4 color,
        DirectX::XMFLOAT2 position = { 0.0f, 0.0f },
        DirectX::XMFLOAT2 size = { 100.0f, 100.0f }
    );

    virtual ~GameObject();

    virtual void Update(float deltaTime, InputManager* input);
    void Render(ID3D11DeviceContext* deviceContext);
   
    DirectX::XMMATRIX GetWorldMatrix() const;

    // --- Getters and Setters ---
    DirectX::XMFLOAT2 GetPosition() const { return m_position; }
    void SetPosition(DirectX::XMFLOAT2 pos) { m_position = pos; }

    DirectX::XMFLOAT2 GetSize() const { return m_size; }
    void SetSize(DirectX::XMFLOAT2 s) { m_size = s; }

    // --- State and Properties ---
    bool IsActive() const { return m_isActive; }
    void SetActive(bool value) { m_isActive = value; }

    // --- Rendering Properties ---
    Texture* GetTexture() const { return m_texture.get(); }
    DirectX::XMFLOAT4 GetColor() const { return m_color; }
    int GetIndexCount() const;

protected:
    // Transform properties
    DirectX::XMFLOAT2 m_position;
    DirectX::XMFLOAT2 m_size;
    float m_rotationZ; // Rotation in degrees

    // State
    bool m_isActive;

    // Rendering components
    std::shared_ptr<QuadModel> m_model;   // Shared geometry
    std::unique_ptr<Texture> m_texture;   // Optional texture
    DirectX::XMFLOAT4 m_color;            // Used if texture is null
};