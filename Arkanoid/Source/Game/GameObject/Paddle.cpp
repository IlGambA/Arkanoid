////////////////////////////////////////////////////////////////////////////////
// Filename: Paddle.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Paddle.h"
#include "../GameConfig.h"
#include "../../Engine/Graphics/Models/QuadModel.h"
#include "../../Engine/Input/InputManager.h"


using namespace DirectX;

// The constructor initializes the base GameObject with paddle-specific values from GameConfig.
Paddle::Paddle(std::shared_ptr<QuadModel> model, ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::string& textureFilename)
    : GameObject
    (
        model,
        device,
        deviceContext,
        textureFilename,
        GameConfig::PADDLE_POSITION,
        GameConfig::PADDLE_SIZE
    ),
    m_speed {GameConfig::PADDLE_SPEED}
{
}

Paddle::Paddle(std::shared_ptr<QuadModel> model, DirectX::XMFLOAT4 color)
    : GameObject 
    (
        model,
        color,
        GameConfig::PADDLE_POSITION,
        GameConfig::PADDLE_SIZE
    ),
    m_speed{ GameConfig::PADDLE_SPEED }
{
}

void Paddle::Update(float deltaTime, InputManager* input)
{
    // Call the base class Update
    GameObject::Update(deltaTime, input);

    // Handle player-controlled movement.
    HandleMovement(deltaTime, input);
}

void Paddle::Reset()
{
    SetPosition(GameConfig::PADDLE_POSITION);
}

void Paddle::HandleMovement(float deltaTime, InputManager* input)
{
    float screenBorder = (GameConfig::VIRTUAL_WIDTH * 0.5f) - (GetSize().x * 0.5f);
    auto pos = GetPosition();

    if (input->IsKeyDown(VK_LEFT))
    {
        if (pos.x >= -screenBorder)
        {
            pos.x -= GetSpeed() * deltaTime;
            SetPosition(DirectX::XMFLOAT2({ pos.x, pos.y }));
        }
    }

    if (input->IsKeyDown(VK_RIGHT))
    {
        if (pos.x <= screenBorder)
        {
            pos.x += GetSpeed() * deltaTime;
            SetPosition(DirectX::XMFLOAT2({ pos.x, pos.y }));
        }
    }
}