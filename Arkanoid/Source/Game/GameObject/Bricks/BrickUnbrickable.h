////////////////////////////////////////////////////////////////////////////////
// Filename: BrickUnbrickable.h
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "Brick.h"

class InputManager;
class QuadModel;

class BrickUnbrickable : public Brick
{
public:
    BrickUnbrickable(
        std::shared_ptr<QuadModel> model,
        ID3D11Device* device,
        ID3D11DeviceContext* deviceContext,
        const std::string& textureFilename
    );

    BrickUnbrickable(
        std::shared_ptr<QuadModel> model,
        DirectX::XMFLOAT4 color
    );

    virtual ~BrickUnbrickable() = default;

    void OnCollision(GameObject& otherObject) override;

};