////////////////////////////////////////////////////////////////////////////////
// Filename: ParticleSystem.cpp
////////////////////////////////////////////////////////////////////////////////

#include "ParticleSystem.h"
#include "../../Engine/Graphics/Core/D3D11Renderer.h"
#include "../../Engine/Graphics/Shaders/ColorShader.h"
#include "../../Engine/Graphics/Models/BaseModel.h"
#include "../../Game/GameObject/Ball.h"
#include "../GameConfig.h"

using namespace DirectX;

ParticleSystem::ParticleSystem(ID3D11Device* device, std::shared_ptr<BaseModel> model)
    : m_particleModel(model)
{
    // Pre-allocate a pool of particles
    m_particlePool.resize(500);
}

void ParticleSystem::Update(float deltaTime)
{
    // Update all living particles
    for (auto& particle : m_particlePool)
    {
        if (particle.IsAlive())
        {
            // Decrease lifetime
            particle.lifetime -= deltaTime/1.5f;

            // Fade out (alpha decreases as lifetime runs out)
            // Assuming initial lifetime is 0.5f
            particle.color.w = (particle.lifetime / 2.0f);

            // Shrink
            float scale = (particle.lifetime / 0.5f);
            particle.size.x = GameConfig::BALL_SIZE * scale;
            particle.size.y = GameConfig::BALL_SIZE * scale;
        }
    }
}

void ParticleSystem::EmitFrom(const Ball& ball)
{
    // Find an inactive particle in the pool to reuse
    Particle& particle = m_particlePool[m_poolIndex];

    particle.position = ball.GetPosition();
    particle.size = ball.GetSize();
    particle.color = { 0.416f, 0.004f, 0.263f,0.5f };
    particle.lifetime = 0.5f; // Particle will live for 0.5 seconds

    // Move to the next particle in the pool
    m_poolIndex = (m_poolIndex + 1) % m_particlePool.size();
}

void ParticleSystem::Render(ID3D11DeviceContext* deviceContext, ColorShader* colorShader, DirectX::XMMATRIX viewMatrix, DirectX::XMMATRIX orthoMatrix)
{
    // Render the particle model once (sets up the vertex and index buffers)
    m_particleModel->Render(deviceContext);

    // Draw each active (alive) particle
    for (const auto& particle : m_particlePool)
    {
        if (particle.IsAlive())
        {
            // Build the world matrix for this particle
            // Apply scaling based on particle size
            XMMATRIX scaleMatrix = XMMatrixScaling(particle.size.x, particle.size.y, 1.0f);

            // Apply translation based on particle position
            XMMATRIX translationMatrix = XMMatrixTranslation(particle.position.x, particle.position.y, 0.0f);

            // Final world matrix = scale * translation
            XMMATRIX worldMatrix = scaleMatrix * translationMatrix;

            // Render the particle using the color shader
            colorShader->Render(
                deviceContext,
                m_particleModel->GetIndexCount(),
                worldMatrix,
                viewMatrix,
                orthoMatrix,
                particle.color
            );
        }
    }
}