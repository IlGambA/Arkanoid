////////////////////////////////////////////////////////////////////////////////
// Filename: BrickUnbrickable.cpp
////////////////////////////////////////////////////////////////////////////////
#include "BrickUnbrickable.h"

BrickUnbrickable::BrickUnbrickable(std::shared_ptr<QuadModel> model, ID3D11Device* device, ID3D11DeviceContext* deviceContext, const std::string& textureFilename)
	:
	Brick(model, device, deviceContext, textureFilename)
{
	SetHealth(INT_MAX);
	SetScore(0);

}

BrickUnbrickable::BrickUnbrickable(std::shared_ptr<QuadModel> model, DirectX::XMFLOAT4 color)
	: 
	Brick(model,color)
{
	SetHealth(INT_MAX);
	SetScore(0);
}

void BrickUnbrickable::OnCollision(GameObject& otherObject)
{
	Brick::OnCollision(otherObject);
}
