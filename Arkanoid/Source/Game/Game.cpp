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
#include "GameObject/Bricks/Brick.h"
#include "GameObject/Bricks/BrickUnbrickable.h"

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
    m_screenDimension{ screenWidth,screenHeight },
    m_totalScore {0},
    m_countBrickUnbrickable{ 0 }
{
    std::random_device rd;
    m_rng.seed(rd());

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
    m_font = std::make_unique<Font>(d3dDevice, d3dDeviceContext, "./Assets/Fonts/font.fnt", "./Assets/Textures/font.png");
   
    //Text to show
    std::string text1 = m_d3dRenderer->GetVideoCardInfo();
   
    // Create and initialize text object.
    m_textString1 = std::make_unique<Text>(
        d3dDevice, 
        d3dDeviceContext, 
        32, 
        m_font.get(), 
        text1, 
        0.0f, 
        -(GameConfig::VIRTUAL_HEIGHT/2.0f-30.0f), 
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

    std::string ballLife = "LIFE: " + std::to_string(m_ball->GetRemainingLives());
    m_textBallLives = std::make_unique<Text>(
        d3dDevice,
        d3dDeviceContext,
        32,
        m_font.get(),
        ballLife,
        -(GameConfig::VIRTUAL_WIDTH  / 2 - 100),
        -(GameConfig::VIRTUAL_HEIGHT / 2 - 30),
        Text::Alignment::Center,
        XMFLOAT3{ 1.0f, 0.0f, 0.0f }
    );


    std::string totalScore = "SCORE: " + std::to_string(m_totalScore);
    m_textTotalScore = std::make_unique<Text>(
        d3dDevice,
        d3dDeviceContext,
        32,
        m_font.get(),
        totalScore,
        (GameConfig::VIRTUAL_WIDTH / 2 - 150),
        -(GameConfig::VIRTUAL_HEIGHT / 2 - 30),
        Text::Alignment::Center,
        XMFLOAT3{ 1.0f, 1.0f, 0.0f }
    );


    GenerateBricks(GameConfig::BRICK_ROWS, GameConfig::BRICK_COLS);
}

Game::~Game() = default;

bool Game::Frame(float deltaTime)
{
    if (m_ball->GetRemainingLives() <= 0) return Render();

    m_paddle->Update(deltaTime, m_input);
    m_ball->Update(deltaTime, m_input);

    std::string ballLivesText = "LIVES: " + std::to_string(m_ball->GetRemainingLives());
    m_textBallLives->UpdateText(m_d3dRenderer->GetDeviceContext(), m_font.get(), ballLivesText);

    HandleBallLaunch();
    HandleCollisions();
    
    std::string currentScoreText = "SCORE: " + std::to_string(m_totalScore);
    m_textTotalScore->UpdateText(m_d3dRenderer->GetDeviceContext(), m_font.get(), currentScoreText);


    NextLevel();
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

    //Render TEXT
    RenderText(m_textString1, worldMatrix, viewMatrix, orthoMatrix);
    RenderText(m_textBallLives, worldMatrix, viewMatrix, orthoMatrix);
    RenderText(m_textTotalScore, worldMatrix, viewMatrix, orthoMatrix);

    // Render GameObject
    RenderGameObject(m_paddle.get(), viewMatrix, orthoMatrix);
    RenderGameObject(m_ball.get(), viewMatrix, orthoMatrix);
    
    for (auto& brick : m_bricks)
    {
        RenderGameObject(brick.get(), viewMatrix, orthoMatrix);
    }

    // Restore the render states now that 2D rendering is complete.
    m_d3dRenderer->TurnZBufferOn();
    m_d3dRenderer->DisableAlphaBlending();

    // Present the rendered scene to the screen.
    m_d3dRenderer->EndScene();

    return true;
}

void Game::RenderGameObject(GameObject* gameObject, const  XMMATRIX& viewMatrix, const  XMMATRIX& orthoMatrix)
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

void Game::RenderText(const std::unique_ptr<Text>& text, const DirectX::XMMATRIX& worldMatrix, const DirectX::XMMATRIX& viewMatrix, const DirectX::XMMATRIX& orthoMatrix)
{
    text->Render(m_d3dRenderer->GetDeviceContext());
    
    m_fontShader->Render(m_d3dRenderer->GetDeviceContext(), text->GetIndexCount(), worldMatrix, viewMatrix, orthoMatrix,
        m_font->GetTexture(), text->GetPixelColor());
}

void Game::HandleCollisions()
{
    // Ball vs Paddle
    if (CheckCollisionCircleAABB(*m_ball, *m_paddle))
    {
        m_paddle->OnCollision(*m_ball);
        m_ball->OnCollision(*m_paddle);
    }
    for (auto& brick : m_bricks)
    {
        if (brick->IsActive() && CheckCollisionCircleAABB(*m_ball, *brick))
        {
            m_ball->OnCollision(*brick);
            brick->OnCollision(*m_ball);
            m_totalScore += brick->GetScore();
            break;
        }
    }

    // After collisions remove inactive bricks
    m_bricks.erase(std::remove_if(m_bricks.begin(), m_bricks.end(),
        [](const std::unique_ptr<Brick>& b) { return !b->IsActive(); }),
        m_bricks.end());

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

void Game::GenerateBricks(int rows, int cols)
{
    // Width-based calculation
    const float gridAreaWidth = GameConfig::VIRTUAL_WIDTH * GameConfig::GRID_HORIZONTAL_COVERAGE;
    const float slotWidth = gridAreaWidth / cols;
    const float idealWidth = slotWidth * (1.0f - GameConfig::PADDING_RATIO);

    // Height-based calculation
    const float gridAreaHeight = GameConfig::VIRTUAL_HEIGHT * GameConfig::GRID_VERTICAL_COVERAGE;
    const float slotHeight = gridAreaHeight / rows;
    const float idealHeight = slotHeight * (1.0f - GameConfig::PADDING_RATIO);

    // Limiting factor
    const float widthFromHeight = idealHeight * GameConfig::BRICK_ASPECT_RATIO;
    const float unboundedBrickWidth = (std::min)(idealWidth, widthFromHeight);

    // Apply max size
    const float brickWidth = (std::min)(unboundedBrickWidth, GameConfig::MAX_BRICK_WIDTH);

    // Derive other dimensions
    const float brickHeight = brickWidth / GameConfig::BRICK_ASPECT_RATIO;
    const float paddingX = (brickWidth / (1.0f - GameConfig::PADDING_RATIO)) * GameConfig::PADDING_RATIO;
    const float paddingY = (brickHeight / (1.0f - GameConfig::PADDING_RATIO)) * GameConfig::PADDING_RATIO;

    // Starting position
    const float totalGridWidth = (cols * brickWidth) + ((cols - 1) * paddingX);
    const float startX = -totalGridWidth / 2.0f + (brickWidth / 2.0f);
    const float startY = (GameConfig::VIRTUAL_HEIGHT / 2.0f) - GameConfig::GRID_MARGIN_TOP - (brickHeight / 2.0f);

    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < cols; ++x)
        {
            std::unique_ptr<Brick> brick;
            std::uniform_int_distribution<int> brickChoose(0, 5);
            int choice = brickChoose(m_rng);

            switch (choice)
            {
            case 0:                                 
                brick = std::make_unique<BrickUnbrickable>(m_quadModel, DirectX::XMFLOAT4{ 0.5f,0.5f,0.5f,1 });
                ++m_countBrickUnbrickable;
                break;

            default:
                brick = std::make_unique<Brick>(m_quadModel, DirectX::XMFLOAT4({ 0,0,1,1 }));
            }

            brick->SetSize({ brickWidth, brickHeight });

            float posX = startX + x * (brickWidth + paddingX);
            float posY = startY - y * (brickHeight + paddingY);

            brick->SetPosition({ posX, posY });
            m_bricks.push_back(std::move(brick));
        }
    }
}

void Game::NextLevel()
{
    if (m_bricks.size()- m_countBrickUnbrickable != 0) return;
    
    m_bricks.clear();
    m_countBrickUnbrickable = 0;
    std::uniform_int_distribution<int> randomRaw(2, 10);
    std::uniform_int_distribution<int> randomCol(2, 10);
    
    if (m_ball->GetRemainingLives() <= GameConfig::BALL_INITIAL_LIVES) m_ball->AddLives(1);
    GenerateBricks(randomRaw(m_rng), randomCol(m_rng));

    m_paddle->Reset();
    m_ball->Reset();

}
