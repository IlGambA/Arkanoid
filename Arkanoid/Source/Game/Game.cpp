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
#include "../Engine/Graphics/Models/CircleModel.h"

#include "../Engine/Input/InputManager.h"

#include "Text.h"

#include "GameObject/Paddle.h"
#include "GameObject/Ball.h"

using namespace DirectX;

bool CheckCollisionCircleAABB(const Ball& ball, const GameObject& box)
{
    // Coordinates of the center of the ball and its radius
    DirectX::XMFLOAT2 ballCenter = ball.GetPosition();
    float ballRadius = ball.GetSize().x / 2.0f; // the scale is the diameter

    // Coordinates of the center of the box and its half-dimensions
    DirectX::XMFLOAT2 boxCenter = box.GetPosition();
    DirectX::XMFLOAT2 boxHalfSize = { box.GetSize().x / 2.0f, box.GetSize().y / 2.0f };

    // Find the closest point on the box to the center of the ball
    float closestX = (std::max)(boxCenter.x - boxHalfSize.x, (std::min)(ballCenter.x, boxCenter.x + boxHalfSize.x));
    float closestY = (std::max)(boxCenter.y - boxHalfSize.y, (std::min)(ballCenter.y, boxCenter.y + boxHalfSize.y));

    // Calculate the distance between this point and the center of the ball
    float distanceX = ballCenter.x - closestX;
    float distanceY = ballCenter.y - closestY;

    // If the squared distance is less than the squared radius, collision
    return (distanceX * distanceX + distanceY * distanceY) < (ballRadius * ballRadius);
}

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
    m_font = std::make_unique<Font>(d3dDevice, d3dDeviceContext, "./Assets/Fonts/font01.txt", "./Assets/Textures/font01.png");
   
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
    m_circleModel = std::make_shared<CircleModel>(d3dDevice);


    //PADDLE
    m_paddle = std::make_unique<Paddle>(
        m_quadModel,
        d3dDevice,
        d3dDeviceContext,
        "./Assets/Textures/paddle.png"
    );

    //BALL
    m_ball = std::make_unique<Ball>(
        m_circleModel, 
        DirectX::XMFLOAT4({ 1,1,1,1 })
    );

}

Game::~Game() = default;

bool Game::Frame(float deltaTime)
{
    m_paddle->Update(deltaTime, m_input);
    m_ball->Update(deltaTime, m_input);
    HandleBallLaunch();
    HandleCollisions();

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

    // Render GameObject
    RenderGameObject(m_paddle.get(), viewMatrix, orthoMatrix);
    RenderGameObject(m_ball.get(), viewMatrix, orthoMatrix);

    // Restore the render states now that 2D rendering is complete.
    m_d3dRenderer->TurnZBufferOn();
    m_d3dRenderer->DisableAlphaBlending();

    // Present the rendered scene to the screen.
    m_d3dRenderer->EndScene();

    return true;
}

void Game::RenderGameObject(GameObject* gameObject, XMMATRIX viewMatrix, XMMATRIX orthoMatrix)
{
    if (gameObject && gameObject->IsActive())
    {
        //Prepare the geometry
        gameObject->Render(m_d3dRenderer->GetDeviceContext());

        //Choose the correct shader and render
        if (gameObject->GetTexture()) // If it has a texture
        {
            // This part is not used for your current paddle, but it's here for completeness
            m_textureShader->Render(
                m_d3dRenderer->GetDeviceContext(),
                gameObject->GetIndexCount(),
                gameObject->GetWorldMatrix(),
                viewMatrix,
                orthoMatrix,
                gameObject->GetTexture()->GetTexture()
            );
        }
        else // If it's a solid color object
        {
            // Need the ColorShader to draw
            m_colorShader->Render(
                m_d3dRenderer->GetDeviceContext(),
                gameObject->GetIndexCount(),
                gameObject->GetWorldMatrix(),
                viewMatrix,
                orthoMatrix,
                gameObject->GetColor()
            );
        }
    }
}

void Game::HandleCollisions()
{
    // Ball vs Paddle
    if (CheckCollisionCircleAABB(*m_ball, *m_paddle))
    {
        m_paddle->OnCollision(*m_ball);
        m_ball->OnCollision(*m_paddle);
    }
}

void Game::HandleBallLaunch()
{
    m_ball->UpdateLaunchState(m_input);
    if (!m_ball->IsLaunched())
    {
        m_ball->SetPosition(
            { 
                m_paddle->GetPosition().x, 
                m_paddle->GetPosition().y + (m_paddle->GetSize().y / 2.0f) + (m_ball->GetSize().y / 2.0f) 
            }
        );
    }
}
