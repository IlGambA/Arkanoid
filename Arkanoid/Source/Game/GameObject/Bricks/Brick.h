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
    enum class State { Intact, Dissolving, Destroyed };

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

    int GetHealth() const { return m_health; };
    void SetHealth(int health);

    int GetScore() const { return m_brickScore; };
    void SetScore(int newScore);
    float GetDissolveValue() const;
    State GetState() const { return m_state; }

private:
    int m_health;
    int m_brickScore;
    State m_state;
    float m_dissolveTimer;
};