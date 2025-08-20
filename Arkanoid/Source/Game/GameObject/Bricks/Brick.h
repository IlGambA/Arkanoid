////////////////////////////////////////////////////////////////////////////////
// Filename: Brick.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include "../GameObject.h"

class InputManager;
class QuadModel;

class Brick : public GameObject
{
public:
    Brick(
        std::shared_ptr<QuadModel> model,
        ID3D11Device* device,
        ID3D11DeviceContext* deviceContext,
        const std::string& textureFilename
    );

    Brick(
        std::shared_ptr<QuadModel> model,
        DirectX::XMFLOAT4 color
    );

    virtual ~Brick() = default;

    void Update(float deltaTime, InputManager* input) override;

    void Reset();
    void OnCollision(GameObject& otherObject) override;

    const int GetHealth() { return m_health; };
    void SetHealth(int health);

    const int GetScore() { return m_brickScore; };
    void SetScore(int newScore);

private:
    int m_health;
    int m_brickScore;
};