////////////////////////////////////////////////////////////////////////////////
// Filename: Game.cpp
////////////////////////////////////////////////////////////////////////////////
#include "Game.h"
#include "GameConfig.h"
#include "../Engine/Graphics/Core/D3D11Renderer.h"
#include "../Engine/Graphics/Cameras/Camera.h"
#include "../Engine/Graphics/Shaders/FontShader.h" 
#include "../Engine/Graphics/Resources/Font.h"
#include "Text.h"
#include "../Engine/Input/InputManager.h"

#include <string>

using namespace DirectX;

// The constructor now handles all initialization, creating engine components
// using std::make_unique for safe and automatic memory management.
Game::Game(HWND hwnd, InputManager* input, int screenWidth, int screenHeight)
    : 
    m_input{ input },
    m_screenDimension{ screenWidth,screenHeight }
{
    // Create and initialize the Direct3D renderer object.
    m_d3dRenderer = std::make_unique<D3D11Renderer>(screenWidth, screenHeight, GameConfig::VSYNC_ENABLED, hwnd, GameConfig::FULL_SCREEN, GameConfig::SCREEN_DEPTH, GameConfig::SCREEN_NEAR);

    // Create and initialize the camera object.
    m_camera = std::make_unique<Camera>();
    m_camera->SetPosition(0.0f, 0.0f, -10.0f);
    m_camera->UpdateViewMatrix(); // Initial calculation of the view matrix.

    // Create and initialize the font shader object.
    // Paths are now relative to the executable, following our project structure.
    m_fontShader = std::make_unique<FontShader>(m_d3dRenderer->GetDevice(), hwnd, L"./Assets/Shaders/font.hlsl");

    // Create and initialize the font object.
    m_font = std::make_unique<Font>(m_d3dRenderer->GetDevice(), m_d3dRenderer->GetDeviceContext(), "./Assets/Fonts/font01.txt", "./Assets/Textures/font01.tga");

    // Use std::string for text content, which is safer than char arrays.
   
    std::string text1 = m_d3dRenderer->GetVideoCardInfo();
    std::string text2 = std::to_string(m_d3dRenderer->GetVideoCardMemory());
   
    // Create and initialize the first text object.
    m_textString1 = std::make_unique<Text>(m_d3dRenderer->GetDevice(), m_d3dRenderer->GetDeviceContext(), 32, m_font.get(), text1, 10, 10, XMFLOAT3{ 0.0f, 1.0f, 0.0f });

    // Create and initialize the second text object.
    m_textString2 = std::make_unique<Text>(m_d3dRenderer->GetDevice(), m_d3dRenderer->GetDeviceContext(), 32, m_font.get(), text2, 10, static_cast<int>(GameConfig::VIRTUAL_WIDTH/2 - 10), XMFLOAT3{ 1.0f, 1.0f, 0.0f });
}

Game::~Game() = default;

bool Game::Frame()
{
   //GAME LOGIC
    return Render();
}

void Game::OnResize(int newWidth, int newHeight)
{
    if (m_screenDimension.x == newWidth && m_screenDimension.y == newHeight || newWidth == 0 || newHeight == 0)
    {
        return;
    }
    m_screenDimension.x = newWidth;
    m_screenDimension.y = newHeight;


    if (m_d3dRenderer)
    {
        m_d3dRenderer->Resize(newWidth, newHeight);
    }
}

bool Game::Render()
{
    // Clear the screen to begin the scene.
    m_d3dRenderer->BeginScene(0.0f, 0.0f, 0.0f, 1.0f);

    // Get the world, view, and projection matrices.
    XMMATRIX worldMatrix = m_d3dRenderer->GetWorldMatrix();
    XMMATRIX viewMatrix = m_camera->GetViewMatrix();
    XMMATRIX orthoMatrix = m_d3dRenderer->GetOrthoMatrix();

    // Prepare for 2D rendering: turn off the Z buffer and turn on alpha blending.
    m_d3dRenderer->TurnZBufferOff();
    m_d3dRenderer->EnableAlphaBlending();

    // Render the first text string.
    // 1. Put the text's vertex/index buffers on the pipeline.
    m_textString1->Render(m_d3dRenderer->GetDeviceContext());
    // 2. Use the font shader to draw the geometry.
    m_fontShader->Render(m_d3dRenderer->GetDeviceContext(), m_textString1->GetIndexCount(), worldMatrix, viewMatrix, orthoMatrix,
        m_font->GetTexture(), m_textString1->GetPixelColor());

    // Render the second text string.
    m_textString2->Render(m_d3dRenderer->GetDeviceContext());
    m_fontShader->Render(m_d3dRenderer->GetDeviceContext(), m_textString2->GetIndexCount(), worldMatrix, viewMatrix, orthoMatrix,
        m_font->GetTexture(), m_textString2->GetPixelColor());

    // Restore the render states now that 2D rendering is complete.
    m_d3dRenderer->TurnZBufferOn();
    m_d3dRenderer->DisableAlphaBlending();

    // Present the rendered scene to the screen.
    m_d3dRenderer->EndScene();

    return true;
}