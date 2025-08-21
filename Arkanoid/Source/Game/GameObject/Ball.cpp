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

    // Call parent class update first
    GameObject::Update(deltaTime, input);

    // Bounce logic - check for wall collisions
    // Calculate where the ball will be next frame
    float nextPosX = m_position.x + m_velocity.x * deltaTime;
    float nextPosY = m_position.y + m_velocity.y * deltaTime;

    // Define screen boundaries (accounting for ball radius so it doesn't go halfway through walls)
    float ballRadiusX = GetSize().x / 2.0f;
    float ballRadiusY = GetSize().y / 2.0f;

    float topBorder = (GameConfig::VIRTUAL_HEIGHT / 2.0f) - ballRadiusY;
    float bottomBorder = -topBorder + 40; // +40 leaves space for bottom UI
    float rightBorder = (GameConfig::VIRTUAL_WIDTH / 2.0f) - ballRadiusX;
    float leftBorder = -rightBorder;

    // Check collisions with FUTURE position (prevents ball from getting stuck in walls)
    if (nextPosY >= topBorder)
    {
        // Hit top wall - reverse vertical velocity
        m_velocity.y = -m_velocity.y;

        // Clamp position to prevent ball from going through wall
        // This fixes potential tunneling issues
        m_position.y = (std::max)(bottomBorder, (std::min)(m_position.y, topBorder));
    }

    if (nextPosX >= rightBorder || nextPosX <= leftBorder)
    {
        // Hit side walls - reverse horizontal velocity
        m_velocity.x = -m_velocity.x;

        // Clamp horizontal position too
        m_position.x = (std::max)(leftBorder, (std::min)(m_position.x, rightBorder));
    }

    // Apply velocity to update actual position
    // This happens after collision check so velocity might already be reversed
    m_position.x += m_velocity.x * deltaTime;
    m_position.y += m_velocity.y * deltaTime;

    // Game over condition - ball fell below bottom boundary
    if (m_position.y <= bottomBorder)
    {
        m_remainingLives -= 1;
        Reset(); // respawn ball for next attempt
    }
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

DirectX::XMFLOAT2 Ball::GetVelocity()
{
    return m_velocity;
}

void Ball::SetVelocity(DirectX::XMFLOAT2 newVelocity)
{
    m_velocity = newVelocity;
}

/**
 * Reset ball to initial state after game over or level restart
 * Returns ball to starting position, velocity, and launched state
 */
void Ball::Reset()
{
    m_velocity = GameConfig::BALL_INITIAL_VELOCITY;
    m_ballLaunched = false; // need to press space again
    SetSize(DirectX::XMFLOAT2({ GameConfig::BALL_SIZE, GameConfig::BALL_SIZE })); // reset size in case it was modified
}

/**
 * Handle collision with other game objects
 * Special case for paddle collision
 * Everything else uses generic rebound logic
 */
void Ball::OnCollision(GameObject& otherObject)
{
    // Paddle collision
    if (dynamic_cast<Paddle*>(&otherObject))
    {
        return; // don't do generic rebound
    }
    // For bricks use standard bounce physics
    ResolveGenericRebound(otherObject);
}

void Ball::AddLives(int livesToAdd)
{
    m_remainingLives += livesToAdd;
}

/**
 * Generic collision response for rectangular objects
 * Determines which side was hit and reverses appropriate velocity component
 */
void Ball::ResolveGenericRebound(const GameObject& otherObject)
{
    auto ballPos = GetPosition();
    auto objectPos = otherObject.GetPosition();

    // Calculate vector from object center to ball center
    float diffX = ballPos.x - objectPos.x;
    float diffY = ballPos.y - objectPos.y;

    // Calculate overlap on each axis to determine collision side
    // Smaller overlap indicates the axis of collision
    float overlapX = (otherObject.GetSize().x / 2.0f) - abs(diffX);
    float overlapY = (otherObject.GetSize().y / 2.0f) - abs(diffY);

    if (overlapX < overlapY) // Hit left or right side
    {
        m_velocity = { -m_velocity.x, m_velocity.y }; // reverse horizontal
    }
    else // Hit top or bottom
    {
        m_velocity = { m_velocity.x, -m_velocity.y }; // reverse vertical
    }
}