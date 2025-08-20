////////////////////////////////////////////////////////////////////////////////
// Filename: Particle.h
////////////////////////////////////////////////////////////////////////////////

#pragma once
#include <directxmath.h>

struct Particle
{
    DirectX::XMFLOAT2 position;
    DirectX::XMFLOAT2 size;
    DirectX::XMFLOAT4 color;
    float lifetime; // How much time (in seconds) this particle has left to live

    bool IsAlive() const { return lifetime > 0.0f; }
};