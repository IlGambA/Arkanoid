////////////////////////////////////////////////////////////////////////////////
// Filename: Game.cpp
////////////////////////////////////////////////////////////////////////////////
#include <string>
#include "GameConfig.h"
#include "Game.h"

#include "../Engine/Graphics/Core/D3D11Renderer.h"
#include "../Engine/Graphics/Cameras/Camera.h"
#include "../Engine/Graphics/Shaders/FontShader.h" 
#include "../Engine/Graphics/Shaders/ColorShader.h" 
#include "../Engine/Graphics/Shaders/TextureShader.h" 
#include "../Engine/Graphics/Resources/Font.h"

#include "../Engine/Graphics/Models/QuadModel.h"

#include "../Engine/Input/InputManager.h"
#include "Text.h"

#include "GameObject/Paddle.h"

using namespace DirectX;

Game::Game(HWND hwnd, InputManager* input, int screenWidth, int screenHeight)
    : 
    m_input{ input },
    m_screenDimension{ screenWidth,screenHeight }
{
    // Create and initialize the Direct3D renderer object.
    m_d3dRenderer = std::make_unique<D3D11Renderer>(screenWidth, screenHeight, GameConfig::VSYNC_ENABLED, hwnd, GameConfig::FULL_SCREEN, GameConfig::SCREEN_DEPTH, GameConfig::SCREEN_NEAR);
    auto d3dDevice = m_d3dRenderer->GetDevice();
    auto d3dDeviceContext = m_d3dRenderer->GetDeviceContext();

    // Create and initialize the camera object.
    m_camera = std::make_unique<Camera>();
    m_camera->SetPosition(0.0f, 0.0f, -10.0f);
    m_camera->UpdateViewMatrix(); // Initial calculation of the view matrix.

    // Create and initialize the font shader object.
    m_fontShader = std::make_unique<FontShader>(d3dDevice, hwnd, L"./Assets/Shaders/font.hlsl");
    m_colorShader = std::make_unique<ColorShader>(d3dDevice, hwnd, L"./Assets/Shaders/color.hlsl");
    m_textureShader = std::make_unique<TextureShader>(d3dDevice, hwnd, L"./Assets/Shaders/texture.hlsl");

    // Create and initialize the font object.
    m_font = std::make_unique<Font>(d3dDevice, d3dDeviceContext, "./Assets/Fonts/font01.txt", "./Assets/Textures/font01.tga");
   
    //Text to show
    std::string text1 = m_d3dRenderer->GetVideoCardInfo();
   
    // Create and initialize text object.
    m_textString1 = std::make_unique<Text>(
        d3dDevice, 
        d3dDeviceContext, 
        32, 
        m_font.get(), 
        text1, 
        0, 
        -static_cast<int>(GameConfig::VIRTUAL_HEIGHT/2 - 10), 
        Text::Alignment::Center,
        XMFLOAT3{ 0.0f, 1.0f, 0.0f }
    );


    //Model for paddle
    m_quadModel = std::make_shared<QuadModel>(d3dDevice);
    
    //PADDLE
    m_paddle = std::make_unique<Paddle>(
        m_quadModel,
        GameConfig::PADDLE_COLOR
    );

}

Game::~Game() = default;

bool Game::Frame(float deltaTime)
{
    m_paddle->Update(deltaTime, m_input);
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

      
    if (m_paddle && m_paddle->IsActive())
    {
        // 1. Prepare the geometry (you already did this)
        m_paddle->Render(m_d3dRenderer->GetDeviceContext());

        // 2. Choose the correct shader and render
        if (m_paddle->GetTexture()) // If it has a texture
        {
            // This part is not used for your current paddle, but it's here for completeness
            m_textureShader->Render(
                m_d3dRenderer->GetDeviceContext(),
                m_paddle->GetIndexCount(),
                m_paddle->GetWorldMatrix(),
                viewMatrix,
                orthoMatrix,
                m_paddle->GetTexture()->GetTexture()
            );
        }
        else // If it's a solid color object
        {
            // We need the ColorShader to draw it!
            m_colorShader->Render(
                m_d3dRenderer->GetDeviceContext(),
                m_paddle->GetIndexCount(),
                m_paddle->GetWorldMatrix(), // Use the paddle's specific world matrix
                viewMatrix,
                orthoMatrix,
                m_paddle->GetColor()
            );
        }
    }


    // Restore the render states now that 2D rendering is complete.
    m_d3dRenderer->TurnZBufferOn();
    m_d3dRenderer->DisableAlphaBlending();

    // Present the rendered scene to the screen.
    m_d3dRenderer->EndScene();

    return true;
}