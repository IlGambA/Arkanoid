////////////////////////////////////////////////////////////////////////////////
// Filename: D3D11Renderer.cpp
////////////////////////////////////////////////////////////////////////////////
#include "D3D11Renderer.h"
#include <stdexcept>
#include <vector>
#include "../../../Game/GameConfig.h"

using namespace DirectX;

// Helper macro for HRESULT checking. Throws a runtime_error on failure.
#define HR(hr, msg) if(FAILED(hr)) { throw std::runtime_error(msg); }

void D3D11Renderer::CreateSizeDependentResources(int width, int height)
{
    // --- 1. Create Render Target View ---
    Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
    HR(m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), &backBuffer), "Failed to get back buffer from swap chain.");
    HR(m_device->CreateRenderTargetView(backBuffer.Get(), nullptr, m_renderTargetView.GetAddressOf()), "Failed to create render target view.");

    // --- 2. Create Depth/Stencil Buffer and View ---
    D3D11_TEXTURE2D_DESC depthBufferDesc{};
    depthBufferDesc.Width = width;
    depthBufferDesc.Height = height;
    depthBufferDesc.MipLevels = 1;
    depthBufferDesc.ArraySize = 1;
    depthBufferDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthBufferDesc.SampleDesc.Count = 1;
    depthBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    depthBufferDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    HR(m_device->CreateTexture2D(&depthBufferDesc, nullptr, m_depthStencilBuffer.GetAddressOf()), "Failed to create depth stencil buffer.");

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc{};
    dsvDesc.Format = depthBufferDesc.Format;
    dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    HR(m_device->CreateDepthStencilView(m_depthStencilBuffer.Get(), &dsvDesc, m_depthStencilView.GetAddressOf()), "Failed to create depth stencil view.");

    // --- 3. Update and Set the Viewport ---
    // This logic implements letterboxing/pillarboxing to maintain the virtual aspect ratio.
    float windowWidth = static_cast<float>(width);
    float windowHeight = static_cast<float>(height);
    float windowAspect = windowWidth / windowHeight;
    float virtualAspect = GameConfig::VIRTUAL_WIDTH / GameConfig::VIRTUAL_HEIGHT;

    float viewportX = 0.0f;
    float viewportY = 0.0f;
    float viewportWidth = windowWidth;
    float viewportHeight = windowHeight;

    if (windowAspect > virtualAspect) // Window is wider than the virtual aspect ratio (letterbox)
    {
        viewportWidth = windowHeight * virtualAspect;
        viewportX = (windowWidth - viewportWidth) / 2.0f;
    }
    else if (windowAspect < virtualAspect) // Window is taller than the virtual aspect ratio (pillarbox)
    {
        viewportHeight = windowWidth / virtualAspect;
        viewportY = (windowHeight - viewportHeight) / 2.0f;
    }

    m_viewport.TopLeftX = viewportX;
    m_viewport.TopLeftY = viewportY;
    m_viewport.Width = viewportWidth;
    m_viewport.Height = viewportHeight;
    m_viewport.MinDepth = 0.0f;
    m_viewport.MaxDepth = 1.0f;
    m_deviceContext->RSSetViewports(1, &m_viewport);

    // --- 4. Update Projection Matrices ---
    // Perspective matrix for 3D rendering
    float fieldOfView = XM_PI / 4.0f;
    float screenAspect = windowWidth / windowHeight;
    m_projectionMatrix = XMMatrixPerspectiveFovLH(fieldOfView, screenAspect, GameConfig::SCREEN_NEAR, GameConfig::SCREEN_DEPTH);

    // Orthographic matrix for 2D rendering, based on virtual dimensions
    m_orthoMatrix = XMMatrixOrthographicLH(GameConfig::VIRTUAL_WIDTH, GameConfig::VIRTUAL_HEIGHT, GameConfig::SCREEN_NEAR, GameConfig::SCREEN_DEPTH);
}


D3D11Renderer::D3D11Renderer(int screenWidth, int screenHeight, bool vsync, HWND hwnd, bool fullscreen, float screenDepth, float screenNear)
    : 
    m_vsync_enabled{ vsync }, 
    m_videoCardMemory{ 0 }
{
    // --- 1. Get Video Card Information ---
    Microsoft::WRL::ComPtr<IDXGIFactory> factory;
    Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
    DXGI_ADAPTER_DESC adapterDesc;

    HR(CreateDXGIFactory(__uuidof(IDXGIFactory), &factory), "Failed to create DXGIFactory.");
    HR(factory->EnumAdapters(0, adapter.GetAddressOf()), "Failed to enumerate adapters.");
    HR(adapter->GetDesc(&adapterDesc), "Failed to get adapter description.");

    m_videoCardMemory = static_cast<int>(adapterDesc.DedicatedVideoMemory / 1024 / 1024);

    // Convert wide-char description to std::string
    char desc[128];
    if (WideCharToMultiByte(CP_UTF8, 0, adapterDesc.Description, -1, desc, sizeof(desc), nullptr, nullptr) > 0) {
        m_videoCardDescription = desc;
    }

    // --- 2. Create Device and Swap Chain ---
    DXGI_SWAP_CHAIN_DESC swapChainDesc{};
    swapChainDesc.BufferCount = 2;
    swapChainDesc.BufferDesc.Width = screenWidth;
    swapChainDesc.BufferDesc.Height = screenHeight;
    swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferDesc.RefreshRate.Numerator = 0;
    swapChainDesc.BufferDesc.RefreshRate.Denominator = 0;
    swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.OutputWindow = hwnd;
    swapChainDesc.SampleDesc.Count = 1;
    swapChainDesc.Windowed = !fullscreen;
    swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

    D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_11_0;
    UINT createDeviceFlags = 0;
#if defined(_DEBUG)
    createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

    HR(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags, &featureLevel, 1,
        D3D11_SDK_VERSION, &swapChainDesc, m_swapChain.GetAddressOf(),
        m_device.GetAddressOf(), nullptr, m_deviceContext.GetAddressOf()), "Failed to create D3D11 device and swap chain.");

    // --- 3. Create Size-Independent Resources ---
    // These resources do not change when the window is resized.

    // Create Depth/Stencil State (Z-Buffer Enabled)
    D3D11_DEPTH_STENCIL_DESC dsDesc{};
    dsDesc.DepthEnable = true;
    dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    dsDesc.DepthFunc = D3D11_COMPARISON_LESS;
    dsDesc.StencilEnable = false; // Stencil is not used in this project
    HR(m_device->CreateDepthStencilState(&dsDesc, m_depthStencilState.GetAddressOf()), "Failed to create depth-stencil state.");

    // Create Depth/Stencil State (Z-Buffer Disabled for 2D)
    D3D11_DEPTH_STENCIL_DESC dsDisabledDesc = dsDesc;
    dsDisabledDesc.DepthEnable = false;
    HR(m_device->CreateDepthStencilState(&dsDisabledDesc, m_depthDisabledStencilState.GetAddressOf()), "Failed to create disabled depth-stencil state.");

    // Create Rasterizer State
    D3D11_RASTERIZER_DESC rasterDesc{};
    rasterDesc.CullMode = D3D11_CULL_BACK;
    rasterDesc.FillMode = D3D11_FILL_SOLID;
    rasterDesc.DepthClipEnable = true;
    HR(m_device->CreateRasterizerState(&rasterDesc, m_rasterState.GetAddressOf()), "Failed to create rasterizer state.");
    m_deviceContext->RSSetState(m_rasterState.Get());

    // Create Blending States
    D3D11_BLEND_DESC blendDesc{};
    blendDesc.RenderTarget[0].BlendEnable = TRUE;
    blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    HR(m_device->CreateBlendState(&blendDesc, m_alphaEnableBlendingState.GetAddressOf()), "Failed to create alpha-enabled blend state.");

    // Additive Blending State
    // Formula: Final = Source * 1 + Destination * 1
    blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
    HR(m_device->CreateBlendState(&blendDesc, m_additiveBlendingState.GetAddressOf()), "Failed to create additive blend state.");


    blendDesc.RenderTarget[0].BlendEnable = FALSE;
    HR(m_device->CreateBlendState(&blendDesc, m_alphaDisableBlendingState.GetAddressOf()), "Failed to create alpha-disabled blend state.");

    // --- 4. Create Initial Size-Dependent Resources ---
    // This call creates the RTV, DSV, Viewport, and matrices for the first time.
    CreateSizeDependentResources(screenWidth, screenHeight);

    // Set the initial world matrix.
    m_worldMatrix = XMMatrixIdentity();
}

D3D11Renderer::~D3D11Renderer()
{
    // Before shutting down, set to windowed mode to avoid exceptions.
    if (m_swapChain)
    {
        m_swapChain->SetFullscreenState(false, nullptr);
    }
}

void D3D11Renderer::BeginScene(float red, float green, float blue, float alpha)
{
    // Re-bind the render targets at the start of each frame.
    // This is necessary for flip-model swap chains.
    m_deviceContext->OMSetRenderTargets(1, m_renderTargetView.GetAddressOf(), m_depthStencilView.Get());

    float color[4] = { red, green, blue, alpha };
    m_deviceContext->ClearRenderTargetView(m_renderTargetView.Get(), color);
    m_deviceContext->ClearDepthStencilView(m_depthStencilView.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);
}

void D3D11Renderer::EndScene()
{
    // Unbind the render targets before presenting.
    // This is a requirement for flip-model swap chains.
    m_deviceContext->OMSetRenderTargets(0, nullptr, nullptr);

    // Present the back buffer to the screen.
    m_swapChain->Present(m_vsync_enabled ? 1 : 0, 0);
}

void D3D11Renderer::Resize(int newWidth, int newHeight)
{
    if (!m_swapChain)
    {
        return; // Do nothing if not initialized
    }

    // --- 1. Release old size-dependent resources ---
    m_deviceContext->OMSetRenderTargets(0, nullptr, nullptr);
    m_renderTargetView.Reset();
    m_depthStencilView.Reset();
    m_depthStencilBuffer.Reset();

    // --- 2. Resize the swap chain buffers ---
    HR(m_swapChain->ResizeBuffers(2, newWidth, newHeight, DXGI_FORMAT_R8G8B8A8_UNORM, 0), "Failed to resize swap chain buffers.");

    // --- 3. Recreate the size-dependent resources ---
    CreateSizeDependentResources(newWidth, newHeight);
}

// --- Functions to control rendering states ---

void D3D11Renderer::TurnZBufferOn()
{
    m_deviceContext->OMSetDepthStencilState(m_depthStencilState.Get(), 1);
}

void D3D11Renderer::TurnZBufferOff()
{
    m_deviceContext->OMSetDepthStencilState(m_depthDisabledStencilState.Get(), 1);
}

void D3D11Renderer::EnableAlphaBlending()
{
    float blendFactor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    m_deviceContext->OMSetBlendState(m_alphaEnableBlendingState.Get(), blendFactor, 0xffffffff);
}

void D3D11Renderer::DisableAlphaBlending()
{
    float blendFactor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    m_deviceContext->OMSetBlendState(m_alphaDisableBlendingState.Get(), blendFactor, 0xffffffff);
}

void D3D11Renderer::EnableAdditiveBlending()
{
    float blendFactor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    m_deviceContext->OMSetBlendState(m_additiveBlendingState.Get(), blendFactor, 0xffffffff);
}
