////////////////////////////////////////////////////////////////////////////////
// Filename: Paddle.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Paddle.h"
#include "../GameConfig.h"
#include "../../Engine/Graphics/Models/QuadModel.h"
#include "../../Engine/Input/InputManager.h"
#include "Ball.h"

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
    m_speed{ GameConfig::PADDLE_SPEED }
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

void Paddle::OnCollision(GameObject& otherObject)
{
    // Only respond if the colliding object is a ball
    Ball* ball = dynamic_cast<Ball*>(&otherObject);
    if (!ball) {
        return; // return for non-ball objects
    }

    // Calculate new velocity based on hit position
    const XMFLOAT2 newVelocity = GetReboundVelocity(*ball);
    ball->SetVelocity(newVelocity);

    // Place ball just above the top of the paddle
    const float paddleTop = GetPosition().y + (GetSize().y * 0.5f);
    const float ballRadius = ball->GetSize().y * 0.5f;
    const float ballX = ball->GetPosition().x;

    ball->SetPosition({ ballX, paddleTop + ballRadius });
}

void Paddle::HandleMovement(float deltaTime, InputManager* input)
{
    float screenBorder = (GameConfig::VIRTUAL_WIDTH * 0.5f) - (GetSize().x * 0.5f);
    
    if (input->IsKeyDown(VK_LEFT))
    {
        if (m_position.x >= -screenBorder)
        {
            m_position.x -= GetSpeed() * deltaTime;
            m_position = { m_position.x, m_position.y };
        }
    }

    if (input->IsKeyDown(VK_RIGHT))
    {
        if (m_position.x <= screenBorder)
        {
            m_position.x += GetSpeed() * deltaTime;
            m_position = { m_position.x, m_position.y };
        }
    }
}

DirectX::XMFLOAT2 Paddle::GetReboundVelocity(Ball& ball) const
{
    const float MAX_ANGLE = GameConfig::PADDLE_MAX_BOUNCE_ANGLE; // Max deflection angle in degrees
    const float PI = 3.14159265359f;

    // Calculate where on the paddle the ball hit
    float hitPosition = (ball.GetPosition().x - GetPosition().x) / (GetSize().x * 0.5f);
    hitPosition = (std::max)(-1.0f, (std::min)(1.0f, hitPosition));
    
    // Convert hit position to bounce angle
    // Center hits go straight up, edge hits go at MAX_ANGLE
    float bounceAngle = hitPosition * MAX_ANGLE;

    // Preserve the ball's current speed, just change direction
    float currentSpeed = (sqrtf(powf(ball.GetVelocity().x, 2) + powf(ball.GetVelocity().y, 2)));
    
    // Convert angle to radians
    float radians = bounceAngle * (PI / 180.0f);

    // Calculate new velocity components using trigonometry
    // sin gives horizontal component, cos gives vertical component
    return DirectX::XMFLOAT2(
        sinf(radians) * currentSpeed,
        cosf(radians) * currentSpeed
    );
}