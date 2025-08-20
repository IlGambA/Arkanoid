////////////////////////////////////////////////////////////////////////////////
// Filename: ParticleSystem.h
////////////////////////////////////////////////////////////////////////////////

#pragma once
#include "Particle.h"
#include <vector>
#include <memory>
#include <d3d11.h>

// Forward declarations
class BaseModel;
class ColorShader;
class D3D11Renderer;
class Ball;

class ParticleSystem
{
public:
    ParticleSystem(ID3D11Device* device, std::shared_ptr<BaseModel> model);
    ~ParticleSystem() = default;

    // Update all active particles (fade, shrink, etc.)
    void Update(float deltaTime);

    // Render all active particles
    void Render(ID3D11DeviceContext* deviceContext, ColorShader* colorShader, DirectX::XMMATRIX viewMatrix, DirectX::XMMATRIX orthoMatrix);

    // Emit a new particle at the ball's position
    void EmitFrom(const Ball& ball);

private:
    // A pool of particles to reuse, avoiding allocations/deallocations
    std::vector<Particle> m_particlePool;
    int m_poolIndex = 0;

    // The shared geometry for all particles
    std::shared_ptr<BaseModel> m_particleModel;

    // Timer to control emission rate
    float m_emitTimer = 0.0f;
    const float m_emitRate = 0.01f; // Emit a new particle every 0.01 seconds
};