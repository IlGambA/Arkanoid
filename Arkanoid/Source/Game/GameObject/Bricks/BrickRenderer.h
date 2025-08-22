////////////////////////////////////////////////////////////////////////////////
// Filename: BrickRenderer.h
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <d3d11.h>
#include <DirectXMath.h>
#include <vector>
#include <memory>
#include <wrl/client.h>

class Brick;
class QuadModel;
class HolographicShader;
class Texture;

class BrickRenderer
{
public:
    struct InstanceData
    {
        DirectX::XMFLOAT4X4 worldMatrix;
        DirectX::XMFLOAT4 color;
        float dissolveValue;
        DirectX::XMFLOAT3 padding;
    };

    BrickRenderer(ID3D11Device* device, size_t maxInstances = 500);
    ~BrickRenderer() = default;

    void UpdateInstanceBuffer(ID3D11DeviceContext* context, const std::vector<std::unique_ptr<Brick>>& bricks);

    void Render(
        ID3D11DeviceContext* context,
        HolographicShader* shader,
        const std::shared_ptr<QuadModel>& model,
        const DirectX::XMMATRIX& viewMatrix,
        const DirectX::XMMATRIX& projectionMatrix,
        ID3D11ShaderResourceView* noiseTexture,
        ID3D11ShaderResourceView* circuitTexture,
        float totalTime
    );

private:
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_instanceBuffer;
    int m_instanceCount;
    size_t m_maxInstances;
};