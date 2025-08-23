////////////////////////////////////////////////////////////////////////////////
// Filename: Ball.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Ball.h"
#include "../GameConfig.h"
#include "../../Engine/Graphics/Models/CircleModel.h"
#include "../../Engine/Input/InputManager.h"
#include "Paddle.h"

using namespace DirectX;

Ball::Ball(std::shared_ptr<CircleModel> model, ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::string& textureFilename)
    : GameObject
    (
        model,
        device,
        deviceContext,
        textureFilename,
        { 0,0 }, // start at center
        { GameConfig::BALL_SIZE,GameConfig::BALL_SIZE }
    ),
    m_velocity{ GameConfig::BALL_INITIAL_VELOCITY }, // get initial speed from config
    m_ballLaunched{ false }, // ball starts stationary
    m_remainingLives {GameConfig::BALL_INITIAL_LIVES}
{
}

Ball::Ball(std::shared_ptr<CircleModel> model, DirectX::XMFLOAT4 color)
    : GameObject
    (
        model,
        color,
        { 0,0 },
        { GameConfig::BALL_SIZE,GameConfig::BALL_SIZE }
    ),
    m_velocity{ GameConfig::BALL_INITIAL_VELOCITY },
    m_ballLaunched{ false },
    m_remainingLives{ GameConfig::BALL_INITIAL_LIVES }
{
}

void Ball::Update(float deltaTime, InputManager* input)
{
    // Don't update if ball hasn't been launched yet
    if (!m_ballLaunched) return;

    m_position.x += m_velocity.x * deltaTime;
    m_position.y += m_velocity.y * deltaTime;
}

void Ball::UpdateLaunchState(InputManager* input)
{
    // Launch ball when spacebar is pressed (only works if not already launched)
    if (!m_ballLaunched && input->WasKeyDown(VK_SPACE))
    {
        m_ballLaunched = true;
    }
}

bool Ball::IsLaunched() const
{
    return m_ballLaunched;
}

DirectX::XMFLOAT2 Ball::GetVelocity() const
{
    return m_velocity;
}

void Ball::SetVelocity(DirectX::XMFLOAT2 newVelocity)
{
    m_velocity = newVelocity;
}

void Ball::Reset()
{
    m_velocity = GameConfig::BALL_INITIAL_VELOCITY;
    m_ballLaunched = false; // need to press space again
    SetSize(DirectX::XMFLOAT2({ GameConfig::BALL_SIZE, GameConfig::BALL_SIZE })); // reset size in case it was modified
}


void Ball::OnCollision(GameObject& otherObject)
{

}

int Ball::GetRemainingLives() const
{
    return m_remainingLives;
}

void Ball::AddLives(int livesToAdd)
{
    m_remainingLives += livesToAdd;
}
