////////////////////////////////////////////////////////////////////////////////
// Filename: GameObject.cpp
////////////////////////////////////////////////////////////////////////////////
#include "GameObject.h"
#include "../../Engine/Graphics/Models/BaseModel.h"
#include "../../Engine/Graphics/Resources/Texture.h"

using namespace DirectX;

// Constructor for TEXTURED objects
GameObject::GameObject(std::shared_ptr<BaseModel> model, ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::string& textureFilename, XMFLOAT2 position, XMFLOAT2 size)
    : 
    m_model{ model },
    m_color{ 0,0,0,0 },
    m_position{ position },
    m_size{ size },
    m_rotationZ{ 0.0f },
    m_isActive{ true }
{
    std::wstring wFilename(textureFilename.begin(), textureFilename.end());
    m_texture = std::make_unique<Texture>(device, deviceContext, wFilename);
}

// Constructor for COLORED objects
GameObject::GameObject(std::shared_ptr<BaseModel> model, XMFLOAT4 color, XMFLOAT2 position, XMFLOAT2 size)
    : 
    m_model{ model },
    m_color{ color },
    m_position{ position },
    m_size{ size },
    m_rotationZ{ 0.0f },
    m_isActive{ true },
    m_texture{ nullptr } // No texture
{
}

GameObject::~GameObject() = default;

void GameObject::Update(float deltaTime, InputManager* input)
{
}

void GameObject::Render(ID3D11DeviceContext* deviceContext)
{
    if (!m_isActive || !m_model) return;
    m_model->Render(deviceContext);
}

XMMATRIX GameObject::GetWorldMatrix() const
{
    // The QuadModel is 1x1, so we use m_size to scale it to the desired dimensions.
    XMMATRIX scaleMatrix = XMMatrixScaling(m_size.x, m_size.y, 1.0f);
    XMMATRIX rotationMatrix = XMMatrixRotationZ(XMConvertToRadians(m_rotationZ));
    XMMATRIX translationMatrix = XMMatrixTranslation(m_position.x, m_position.y, 0.0f);

    return scaleMatrix * rotationMatrix * translationMatrix;
}

int GameObject::GetIndexCount() const
{
    return m_model ? m_model->GetIndexCount() : 0;
}

void GameObject::OnCollision(GameObject& otherObject)
{
}