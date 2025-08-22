////////////////////////////////////////////////////////////////////////////////
// Filename: D3D11Renderer.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

#include <d3d11.h>
#include <directxmath.h>
#include <wrl/client.h>
#include <string>

class D3D11Renderer
{
public:
    // Constructor handles initialization and throws on failure.
    D3D11Renderer(int screenWidth, int screenHeight, bool vsync, HWND hwnd, bool fullscreen, float screenDepth, float screenNear);
    ~D3D11Renderer(); // Destructor handles cleanup.

    void BeginScene(float red, float green, float blue, float alpha);
    void EndScene();

    // Getters for device and context
    ID3D11Device* GetDevice() const { return m_device.Get(); }
    ID3D11DeviceContext* GetDeviceContext() const { return m_deviceContext.Get(); }

    // Getters for matrices
    DirectX::XMMATRIX GetProjectionMatrix() const { return m_projectionMatrix; }
    DirectX::XMMATRIX GetWorldMatrix() const { return m_worldMatrix; }
    DirectX::XMMATRIX GetOrthoMatrix() const { return m_orthoMatrix; }

    // Video card information
    std::string GetVideoCardInfo() const { return m_videoCardDescription; }
    int GetVideoCardMemory() const { return m_videoCardMemory; }

    // Functions to control rendering states
    void TurnZBufferOn();
    void TurnZBufferOff();
    void EnableAlphaBlending();
    void DisableAlphaBlending();
    void EnableAdditiveBlending();

    void Resize(int newWidth, int newHeight);

private:
    // ComPtr will automatically call Release() when the D3D11Renderer object is destroyed.
    Microsoft::WRL::ComPtr<IDXGISwapChain> m_swapChain;
    Microsoft::WRL::ComPtr<ID3D11Device> m_device;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_deviceContext;
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_renderTargetView;
    Microsoft::WRL::ComPtr<ID3D11Texture2D> m_depthStencilBuffer;
    Microsoft::WRL::ComPtr<ID3D11DepthStencilState> m_depthStencilState;
    Microsoft::WRL::ComPtr<ID3D11DepthStencilView> m_depthStencilView;
    Microsoft::WRL::ComPtr<ID3D11RasterizerState> m_rasterState;
    Microsoft::WRL::ComPtr<ID3D11DepthStencilState> m_depthDisabledStencilState;
    Microsoft::WRL::ComPtr<ID3D11BlendState> m_alphaEnableBlendingState;
    Microsoft::WRL::ComPtr<ID3D11BlendState> m_alphaDisableBlendingState;
    Microsoft::WRL::ComPtr<ID3D11BlendState> m_additiveBlendingState;

    DirectX::XMMATRIX m_projectionMatrix;
    DirectX::XMMATRIX m_worldMatrix;
    DirectX::XMMATRIX m_orthoMatrix;
    D3D11_VIEWPORT m_viewport;

    bool m_vsync_enabled;
    int m_videoCardMemory;
    std::string m_videoCardDescription;

    void CreateSizeDependentResources(int width, int height);
};