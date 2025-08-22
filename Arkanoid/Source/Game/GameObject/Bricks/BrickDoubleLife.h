////////////////////////////////////////////////////////////////////////////////
// Filename: BrickDoubleLife.h
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "Brick.h"

class InputManager;
class QuadModel;

class BrickDoubleLife : public Brick
{
public:
    BrickDoubleLife(
        std::shared_ptr<QuadModel> model,
        ID3D11Device* device,
        ID3D11DeviceContext* deviceContext,
        const std::string& textureFilename
    );

    BrickDoubleLife(
        std::shared_ptr<QuadModel> model,
        DirectX::XMFLOAT4 color
    );

    virtual ~BrickDoubleLife() = default;

    void OnCollision(GameObject& otherObject) override;

};