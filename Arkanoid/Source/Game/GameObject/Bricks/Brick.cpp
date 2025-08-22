////////////////////////////////////////////////////////////////////////////////
// Filename: Brick.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Brick.h"
#include "../../GameConfig.h"
#include "../../../Engine/Graphics/Models/QuadModel.h"
#include "../../../Engine/Input/InputManager.h"

using namespace DirectX;

// The constructor initializes the base GameObject with paddle-specific values from GameConfig.
Brick::Brick(std::shared_ptr<QuadModel> model, ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::string& textureFilename)
	: GameObject
	(
		model,
		device,
		deviceContext,
		textureFilename,
		{ 0,0 },
		GameConfig::BRICK_SIZE
	),
	m_health{ 1 },
	m_brickScore{ 100 },
	m_state{ Brick::State::Intact },
	m_dissolveTimer{ 0.0f }
{
}

Brick::Brick(std::shared_ptr<QuadModel> model, DirectX::XMFLOAT4 color)
	: GameObject
	(
		model,
		color,
		{ 0,0 },
		GameConfig::BRICK_SIZE
	),
	m_health{ 1 },
	m_brickScore{ 100 },
	m_state{ Brick::State::Intact },
	m_dissolveTimer{ 0.0f }
{
}

void Brick::Update(float deltaTime, InputManager* input)
{
	if (m_state == State::Dissolving)
	{
		m_dissolveTimer -= deltaTime;
		if (m_dissolveTimer <= 0.0f)
		{
			m_state = State::Destroyed;
			SetActive(false);
		}
	}
}

void Brick::Reset()
{
	SetActive(true);
}

void Brick::OnCollision(GameObject& otherObject)
{
	if (m_state == State::Intact)
	{
		m_health -= 1;
		if (m_health <= 0)
		{
			m_state = State::Dissolving;
			m_dissolveTimer = 0.5f;
		}
	}
}

void Brick::SetHealth(int health)
{
	m_health = health;
}

void Brick::SetScore(int newScore)
{
	m_brickScore = newScore;
}

float Brick::GetDissolveValue() const
{
	if (m_state == State::Dissolving)
	{
		return 1.0f - (m_dissolveTimer / 1.0f);
	}
	return 0.0f;
}