////////////////////////////////////////////////////////////////////////////////
// Filename: BrickRenderer.cpp
////////////////////////////////////////////////////////////////////////////////

#include "BrickRenderer.h"
#include "Brick.h"
#include "../../../Engine/Graphics/Models/QuadModel.h"
#include "../../../Engine/Graphics/Shaders/HolographicShader.h"
#include <stdexcept>

#define HR(hr, msg) if(FAILED(hr)) { throw std::runtime_error(msg); }

using namespace DirectX;

BrickRenderer::BrickRenderer(ID3D11Device* device, size_t maxInstances)
    : m_instanceCount(0), m_maxInstances(maxInstances)
{
    // Instance buffer dynamic for update every frame
    D3D11_BUFFER_DESC instanceBufferDesc = {};
    instanceBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    instanceBufferDesc.ByteWidth = sizeof(InstanceData) * static_cast<UINT>(m_maxInstances);
    instanceBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    instanceBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    HR(device->CreateBuffer(&instanceBufferDesc, nullptr, m_instanceBuffer.GetAddressOf()), "Failed to create instance buffer for BrickRenderer.");
}

void BrickRenderer::UpdateInstanceBuffer(ID3D11DeviceContext* context, const std::vector<std::unique_ptr<Brick>>& bricks)
{
    // Get all bricks active data
    std::vector<InstanceData> instances;
    instances.reserve(bricks.size());

    for (const auto& brick : bricks)
    {
        if (brick->IsActive())
        {
            InstanceData data;
            // Calculate world matrix and transpose 
            XMMATRIX world = brick->GetWorldMatrix();
            XMStoreFloat4x4(&data.worldMatrix, XMMatrixTranspose(world));

            data.color = brick->GetColor();
            data.dissolveValue = brick->GetDissolveValue();
            instances.push_back(data);
        }
    }

    m_instanceCount = static_cast<int>(instances.size());
    if (m_instanceCount == 0) return;

    // Copy data to the buffer on the GPU
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HR(context->Map(m_instanceBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource), "Failed to map instance buffer.");
    memcpy(mappedResource.pData, instances.data(), sizeof(InstanceData) * m_instanceCount);
    context->Unmap(m_instanceBuffer.Get(), 0);
}

void BrickRenderer::Render(
    ID3D11DeviceContext* context,
    HolographicShader* shader,
    const std::shared_ptr<QuadModel>& model,
    const XMMATRIX& viewMatrix,
    const XMMATRIX& projectionMatrix,
    ID3D11ShaderResourceView* noiseTexture,
    ID3D11ShaderResourceView* circuitTexture,
    float totalTime)
{
    if (m_instanceCount == 0) return;

    // Set pipeline buffers
    UINT strides[] = { sizeof(BaseModel::VertexType), sizeof(InstanceData) };
    UINT offsets[] = { 0, 0 };
    ID3D11Buffer* bufferPointers[] = { model->GetVertexBuffer(), m_instanceBuffer.Get() };

    context->IASetVertexBuffers(0, 2, bufferPointers, strides, offsets);
    context->IASetIndexBuffer(model->GetIndexBuffer(), DXGI_FORMAT_R32_UINT, 0);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    // Shader call RenderInstance function
    shader->RenderInstanced(
        context,
        model->GetIndexCount(),
        m_instanceCount,
        viewMatrix,
        projectionMatrix,
        circuitTexture,
        noiseTexture,
        totalTime
    );
}