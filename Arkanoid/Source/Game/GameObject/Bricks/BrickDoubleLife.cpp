////////////////////////////////////////////////////////////////////////////////
// Filename: BrickDoubleLife.cpp
////////////////////////////////////////////////////////////////////////////////
#include "BrickDoubleLife.h"

BrickDoubleLife::BrickDoubleLife(std::shared_ptr<QuadModel> model, ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::string& textureFilename)
	:
	Brick(model, device, deviceContext, textureFilename)
{
	SetHealth(2);
	SetScore(200);

}

BrickDoubleLife::BrickDoubleLife(std::shared_ptr<QuadModel> model, DirectX::XMFLOAT4 color)
	:
	Brick(model, color)
{
	SetHealth(2);
	SetScore(200);
}

void BrickDoubleLife::OnCollision(GameObject& otherObject)
{
	SetColor({ 1.0f, 0.5f, 0.0f, 1.0f });
	Brick::OnCollision(otherObject);
}
