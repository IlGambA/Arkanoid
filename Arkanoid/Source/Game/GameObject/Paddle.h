////////////////////////////////////////////////////////////////////////////////
// Filename: Paddle.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include "GameObject.h"

class InputManager;
class QuadModel;
class Ball;

class Paddle : public GameObject
{
public:
    Paddle(
        std::shared_ptr<QuadModel> model,
        ID3D11Device* device,
        ID3D11DeviceContext* deviceContext,
        const std::string& textureFilename
    );

    Paddle(
        std::shared_ptr<QuadModel> model,
        DirectX::XMFLOAT4 color
    );

    ~Paddle() = default;

    void Update(float deltaTime, InputManager* input) override;

    float GetSpeed() const { return m_speed; };

	void Reset();
    void OnCollision(GameObject& otherObject) override;

private:
	float m_speed;
	void HandleMovement(float deltaTime, InputManager* input);
   
    // Calculate new velocity vector for ball based on where it hits the paddle
    DirectX::XMFLOAT2 GetReboundVelocity(Ball& ball) const;
};