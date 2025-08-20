////////////////////////////////////////////////////////////////////////////////
// Filename: Ball.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include "GameObject.h"
#include <memory>

class CircleModel;
class InputManager;

class Ball : public GameObject
{
public:
    Ball(
        std::shared_ptr<CircleModel> model,
        ID3D11Device* device,
        ID3D11DeviceContext* deviceContext,
        const std::string& textureFilename
    );

    Ball(
        std::shared_ptr<CircleModel> model,
        DirectX::XMFLOAT4 color
    );

    ~Ball() = default;

    void Update(float deltaTime, InputManager* input) override;
    void UpdateLaunchState(InputManager* input);
    bool IsLaunched() const;

    DirectX::XMFLOAT2 GetVelocity();
    void SetVelocity(DirectX::XMFLOAT2 newVelocity);

    void Reset();
    void OnCollision(GameObject& otherObject) override;

    int GetRemainingLives() { return m_remainingLives; };
    void AddLives(int livesToAdd);
private:
    DirectX::XMFLOAT2 m_velocity;
    bool m_ballLaunched;

    void ResolveGenericRebound(const GameObject& otherObject);
    int m_remainingLives;
};