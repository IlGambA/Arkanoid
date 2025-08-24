#include "GameLevel.h"
#include <optional> 

#include "../GameConfig.h"
#include "../Game.h"

#include "../../Engine/Graphics/Core/D3D11Renderer.h"
#include "../../Engine/Graphics/Cameras/Camera.h"
#include "../../Engine/Graphics/Shaders/FontShader.h" 
#include "../../Engine/Graphics/Shaders/ColorShader.h" 
#include "../../Engine/Graphics/Shaders/TextureShader.h" 
#include "../../Engine/Graphics/Shaders/HolographicShader.h" 
#include "../../Engine/Graphics/Resources/Font.h"

#include "../../Engine/Graphics/Models/QuadModel.h"
#include "../../Engine/Graphics/Models/CircleModel.h"

#include "../Effects/ParticleSystem.h"

#include "../../Engine/Input/InputManager.h"

#include "../Text.h"

#include "../GameObject/Paddle.h"
#include "../GameObject/Ball.h"
#include "../GameObject/Bricks/BrickRenderer.h"
#include "../GameObject/Bricks/Brick.h"
#include "../GameObject/Bricks/BrickUnbrickable.h"
#include "../GameObject/Bricks/BrickDoubleLife.h"

using namespace DirectX;

std::optional<DirectX::XMFLOAT2> CheckAABBCollision(const GameObject& a, const GameObject& b)
{
    // Calculate half-extents of each object
    float a_halfX = a.GetSize().x / 2.0f;
    float a_halfY = a.GetSize().y / 2.0f;
    float b_halfX = b.GetSize().x / 2.0f;
    float b_halfY = b.GetSize().y / 2.0f;

    // Calculate distance between centers
    DirectX::XMFLOAT2 delta = {
        b.GetPosition().x - a.GetPosition().x,
        b.GetPosition().y - a.GetPosition().y
    };

    // Calculate overlap on each axis
    float overlapX = (a_halfX + b_halfX) - abs(delta.x);
    float overlapY = (a_halfY + b_halfY) - abs(delta.y);

    // If there's no overlap on either axis, there's no collision
    if (overlapX <= 0 || overlapY <= 0)
    {
        return std::nullopt; // Returns an empty optional
    }

    // Collision ->Calculate the Minimum Translation Vector
    DirectX::XMFLOAT2 penetrationVector;
    if (overlapX < overlapY)
    {
        // Push along the X axis
        float sign = (delta.x > 0) ? 1.0f : -1.0f;
        penetrationVector = { overlapX * sign, 0.0f };
    }
    else
    {
        // Push along the Y axis
        float sign = (delta.y > 0) ? 1.0f : -1.0f;
        penetrationVector = { 0.0f, overlapY * sign };
    }

    return penetrationVector; // Returns the optional containing the vector
}
std::uniform_int_distribution<int> randomRows(GameConfig::MIN_BRICK_ROWS, GameConfig::MAX_BRICK_ROWS);
std::uniform_int_distribution<int> randomCol(GameConfig::MIN_BRICK_COLS, GameConfig::MAX_BRICK_COLS);

GameLevel::GameLevel(Game* game): m_game { game }, m_totalScore{ 0 }, m_countBrickUnbrickable {0}, m_trailEmitTimer{0.0f}, m_musicChannel {0}
{
    std::random_device rd;
    m_rng.seed(rd());
}

void GameLevel::OnEnter()
{
    m_musicChannel = INVALID_CHANNEL_ID;
    m_totalScore = 0;
    ResetLevel();

    //Text to show
    std::string text1 = m_game->GetRenderer()->GetVideoCardInfo();

    // Create and initialize text object.
    m_textGpuInfo = std::make_unique<Text>(
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        128,
        m_game->GetFont(),
        text1,
        0.0f,
        -(GameConfig::VIRTUAL_HEIGHT / 2.0f - 30.0f),
        Text::Alignment::Center,
        XMFLOAT3{ 0.0f, 1.0f, 0.0f }
    );

    //PADDLE
    m_paddle = std::make_unique<Paddle>(
        m_game->GetSharedQuadModel(),
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        m_game->GetExeDirectory() + "Assets/Textures/paddle.png"
    );

    //BALL
    m_ball = std::make_unique<Ball>(
        m_game->GetSharedCircleModel(),
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        m_game->GetExeDirectory() + "Assets/Textures/ball.png"
    );


    m_ballTrail = std::make_unique<ParticleSystem>(m_game->GetRenderer()->GetDevice(), m_game->GetSharedCircleModel());

    std::string ballLife = "LIFE: " + std::to_string(m_ball->GetRemainingLives());
    m_textBallLives = std::make_unique<Text>(
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        32,
        m_game->GetFont(),
        ballLife,
        -(GameConfig::VIRTUAL_WIDTH / 2 - 100),
        -(GameConfig::VIRTUAL_HEIGHT / 2 - 30),
        Text::Alignment::Center,
        XMFLOAT3{ 1.0f, 0.0f, 0.0f }
    );


    std::string totalScore = "SCORE: " + std::to_string(m_totalScore);
    m_textTotalScore = std::make_unique<Text>(
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        32,
        m_game->GetFont(),
        totalScore,
        (GameConfig::VIRTUAL_WIDTH / 2 - 150),
        -(GameConfig::VIRTUAL_HEIGHT / 2 - 30),
        Text::Alignment::Center,
        XMFLOAT3{ 1.0f, 1.0f, 0.0f }
    );

    std::string startGame = "--- PRESS SPACE TO START ---";
    m_textStartGame = std::make_unique<Text>(
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        32,
        m_game->GetFont(),
        startGame,
        0.0f,
        GameConfig::PADDLE_POSITION.y + 100,
        Text::Alignment::Center,
        XMFLOAT3{ 1.0f, 1.0f, 1.0f }
    );


    m_brickRenderer = std::make_unique<BrickRenderer>(m_game->GetRenderer()->GetDevice());
    GenerateBricks(randomRows(m_rng), randomCol(m_rng));


    m_musicChannel = m_game->GetAudioManager()->PlaySound(m_game->GetExeDirectory() + GameConfig::BGM_GAMELEVEL,0.1f);
    

}

void GameLevel::OnExit()
{
    m_textGpuInfo.reset();
    m_textBallLives.reset();
    m_textTotalScore.reset();
    m_textStartGame.reset();

    m_paddle.reset();
    m_ball.reset();
    m_ballTrail.reset();

    for (auto& brick : m_bricks)
    {
        brick.reset();
    }
    m_bricks.clear();
    m_game->GetAudioManager()->StopChannel(m_musicChannel);
}

void GameLevel::Update(float deltaTime)
{
    if (m_ball->GetRemainingLives() <= 0)
    {
        m_game->SetTotalScore(m_totalScore);
        m_game->ChangeLevel("ScoreLevel");
        return;
    }
       
    if (m_bricks.size() - m_countBrickUnbrickable == 0)
    {
        NextLevel();
        return;
    }

    m_paddle->Update(deltaTime, m_game->GetInput());
    m_ball->Update(deltaTime, m_game->GetInput());
    for (auto& brick : m_bricks)
    {
        brick->Update(deltaTime, m_game->GetInput()); // Update dissolve timer
    }

    m_ballTrail->Update(deltaTime);
   
    // Emit new particles from ball
    if (m_ball->IsLaunched())
    {
        const float emitInterval = 0.01f;
        m_trailEmitTimer += deltaTime;

        while (m_trailEmitTimer >= emitInterval)
        {
            m_ballTrail->EmitFrom(*m_ball);
            m_trailEmitTimer -= emitInterval;
        }
    }

    std::string ballLivesText = "LIVES: " + std::to_string(m_ball->GetRemainingLives());
    m_textBallLives->UpdateText(m_game->GetRenderer()->GetDeviceContext(), m_game->GetFont(), ballLivesText);

    HandleBallLaunch();
    HandleCollisions(deltaTime);

    std::string currentScoreText = "SCORE: " + std::to_string(m_totalScore);
    m_textTotalScore->UpdateText(m_game->GetRenderer()->GetDeviceContext(), m_game->GetFont(), currentScoreText);
    m_brickRenderer->UpdateInstanceBuffer(m_game->GetRenderer()->GetDeviceContext(), m_bricks);
}

void GameLevel::Render()
{
    auto renderer = m_game->GetRenderer();
    auto textureShader = m_game->GetTextureShader();
    auto noiseTexture = m_game->GetNoiseTexture();
    auto fontShader = m_game->GetFontShader();

    auto worldMatrix = renderer->GetWorldMatrix();
    auto viewMatrix = m_game->GetCamera()->GetViewMatrix();
    auto orthoMatrix = renderer->GetOrthoMatrix();

    // Prepare for 2D rendering: turn off the Z buffer and turn on alpha blending.
    renderer->TurnZBufferOff();
    renderer->DisableAlphaBlending();

    RenderGameObject(m_paddle.get(), viewMatrix, orthoMatrix);
   

    renderer->EnableAdditiveBlending();
    auto holographicShader = m_game->GetHolographicShader();
    float totalTime = m_game->GetTotalTime();

    m_brickRenderer->Render(
        renderer->GetDeviceContext(),
        m_game->GetHolographicShader(),
        m_game->GetSharedQuadModel(),
        viewMatrix,
        orthoMatrix,
        noiseTexture->GetTexture(),
        m_bricks.empty() ? nullptr : m_bricks[0]->GetTexture()->GetTexture(),
        totalTime
    );


    renderer->EnableAlphaBlending();
    if (m_ballTrail)
    {
        m_ballTrail->Render(renderer->GetDeviceContext(), m_game->GetColorShader(), viewMatrix, orthoMatrix);
    }

    renderer->DisableAlphaBlending();
    RenderGameObject(m_ball.get(), viewMatrix, orthoMatrix);

    renderer->EnableAlphaBlending();
    RenderText(m_textStartGame, worldMatrix, viewMatrix, orthoMatrix);
    RenderText(m_textGpuInfo, worldMatrix, viewMatrix, orthoMatrix);
    RenderText(m_textBallLives, worldMatrix, viewMatrix, orthoMatrix);
    RenderText(m_textTotalScore, worldMatrix, viewMatrix, orthoMatrix);

    // Restore the render states
    renderer->TurnZBufferOn();
    renderer->DisableAlphaBlending();
}

void GameLevel::RenderGameObject(GameObject* gameObject, const  XMMATRIX& viewMatrix, const  XMMATRIX& orthoMatrix)
{
    if (gameObject && gameObject->IsActive())
    {
        //Prepare the geometry
        gameObject->Render(m_game->GetRenderer()->GetDeviceContext());

        //Choose the correct shader and render
        if (gameObject->GetTexture()) // If it has a texture
        {
            // This part is not used for your current paddle, but it's here for completeness
            m_game->GetTextureShader()->Render(
                m_game->GetRenderer()->GetDeviceContext(),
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
            m_game->GetColorShader()->Render(
                m_game->GetRenderer()->GetDeviceContext(),
                gameObject->GetIndexCount(),
                gameObject->GetWorldMatrix(),
                viewMatrix,
                orthoMatrix,
                gameObject->GetColor()
            );
        }
    }
}

void GameLevel::RenderText(const std::unique_ptr<Text>& text, const DirectX::XMMATRIX& worldMatrix, const DirectX::XMMATRIX& viewMatrix, const DirectX::XMMATRIX& orthoMatrix)
{
    text->Render(m_game->GetRenderer()->GetDeviceContext());

    m_game->GetFontShader()->Render(m_game->GetRenderer()->GetDeviceContext(), text->GetIndexCount(), worldMatrix, viewMatrix, orthoMatrix,
        m_game->GetFont()->GetTexture(), text->GetPixelColor());
}

void GameLevel::HandleCollisions(float deltaTime)
{
    // --- Ball vs Paddle ---
    if (m_ball->IsLaunched())
    {
        auto collisionResult = CheckAABBCollision(*m_ball, *m_paddle);
        if (collisionResult.has_value())
        {
            m_paddle->OnCollision(*m_ball);
            m_game->GetAudioManager()->PlaySound(m_game->GetExeDirectory() + GameConfig::SFX_BOUNCE_BALL, 0.5f);
        }
    }
    // --- Ball vs Bricks ---
    for (auto& brick : m_bricks)
    {
        if (brick->IsActive() && brick->GetState() == Brick::State::Intact)
        {
            auto collisionResult = CheckAABBCollision(*m_ball, *brick);
            if (collisionResult.has_value())
            {
                auto penetration = collisionResult.value();
                auto ballPos = m_ball->GetPosition();
                ballPos.x -= penetration.x;
                ballPos.y -= penetration.y;
                m_ball->SetPosition(ballPos);

                auto ballVel = m_ball->GetVelocity();
                if (penetration.x != 0.0f) ballVel.x = -ballVel.x;
                if (penetration.y != 0.0f) ballVel.y = -ballVel.y;
                m_ball->SetVelocity(ballVel);

                brick->OnCollision(*m_ball);    

                if (dynamic_cast<BrickUnbrickable*>(brick.get()) != nullptr)
                {
                    m_game->GetAudioManager()->PlaySound(m_game->GetExeDirectory() + GameConfig::SFX_UNBRICKABLE_BRICK, 0.5f);
                    break;
                }
                if (dynamic_cast<BrickDoubleLife*>(brick.get()) != nullptr)
                {
                    m_game->GetAudioManager()->PlaySound(m_game->GetExeDirectory() + GameConfig::SFX_DOUBLE_BRICK, 0.5f);
                    break;
                }

                m_game->GetAudioManager()->PlaySound(m_game->GetExeDirectory() + GameConfig::SFX_DESTROYED_BRICK, 0.5f);
                break;
            }
        }
        if(brick->GetState() == Brick::State::Destroyed)
        {
            m_totalScore += brick->GetScore();
            break;
        }
    }
    // After collisions remove inactive bricks
    m_bricks.erase(std::remove_if(m_bricks.begin(), m_bricks.end(),
        [](const std::unique_ptr<Brick>& b) { return b->GetState() == Brick::State::Destroyed; }),
        m_bricks.end());


    // --- Ball vs Wall ---
    if (m_ball->IsLaunched())
    {
        XMFLOAT2 ballPos = m_ball->GetPosition();
        XMFLOAT2 ballVel = m_ball->GetVelocity();
        XMFLOAT2 ballSize = m_ball->GetSize();
       
        float nextPosX = ballPos.x + ballVel.x * deltaTime;
        float nextPosY = ballPos.y + ballVel.y * deltaTime;

        float ballRadiusX = ballSize.x / 2.0f;
        float ballRadiusY = ballSize.y / 2.0f;
        float topBorder = (GameConfig::VIRTUAL_HEIGHT / 2.0f) - ballRadiusY;
        float bottomDeathZone = -(GameConfig::VIRTUAL_HEIGHT / 2.0f);
        float rightBorder = (GameConfig::VIRTUAL_WIDTH / 2.0f) - ballRadiusX;
        float leftBorder = -rightBorder;

        bool bounced = false;

        if (nextPosY >= topBorder)
        {
            ballVel.y = -abs(ballVel.y); 
            bounced = true;
        }

        if (nextPosX >= rightBorder || nextPosX <= leftBorder)
        {
            ballVel.x = -ballVel.x;
            bounced = true;
        }

        if (bounced)
        {
            m_game->GetAudioManager()->PlaySound(m_game->GetExeDirectory() + GameConfig::SFX_BOUNCE_BALL,0.5f);
            m_ball->SetVelocity(ballVel);
        }

        if (ballPos.y < bottomDeathZone)
        {
            m_game->GetAudioManager()->PlaySound(m_game->GetExeDirectory() + GameConfig::SFX_DEATH_BALL, 0.5f);
            m_ball->AddLives(-1);
            if (m_ball->GetRemainingLives() > 0)
            {
                m_ball->Reset();
            }
        }
    }
}

void GameLevel::HandleBallLaunch()
{
    m_ball->UpdateLaunchState(m_game->GetInput());
    if (!m_ball->IsLaunched())
    {
        m_ball->SetPosition(
            {
                m_paddle->GetPosition().x,
                m_paddle->GetPosition().y + (m_paddle->GetSize().y / 2.0f) + (m_ball->GetSize().y / 2.0f)
            }
        );
    }
    else
    {
        m_textStartGame->UpdateText(m_game->GetRenderer()->GetDeviceContext(),m_game->GetFont(),"");
    }

}

void GameLevel::GenerateBricks(int rows, int cols)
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

            const std::string circuitTexture = m_game->GetExeDirectory() + "Assets/Textures/brick.png";

            switch (choice)
            {
            case 0:
                brick = std::make_unique<BrickUnbrickable>(
                    m_game->GetSharedQuadModel(),
                    m_game->GetRenderer()->GetDevice(),
                    m_game->GetRenderer()->GetDeviceContext(),
                    circuitTexture
                );
                brick->SetColor({ 0.8f, 0.8f, 0.9f, 1.0f });
                ++m_countBrickUnbrickable;
                break;
            case 1:
            case 2:
                brick = std::make_unique<BrickDoubleLife>(
                    m_game->GetSharedQuadModel(),
                    m_game->GetRenderer()->GetDevice(),
                    m_game->GetRenderer()->GetDeviceContext(),
                    circuitTexture
                );
                brick->SetColor({ 0.5f, 1.0f, 0.2f, 1.0f });
                break;
            default:
                brick = std::make_unique<Brick>(
                    m_game->GetSharedQuadModel(),
                    m_game->GetRenderer()->GetDevice(),
                    m_game->GetRenderer()->GetDeviceContext(),
                    circuitTexture
                );
                brick->SetColor({ 1.0f, 0.5f, 0.0f, 1.0f });
            }

            brick->SetSize({ brickWidth, brickHeight });

            float posX = startX + x * (brickWidth + paddingX);
            float posY = startY - y * (brickHeight + paddingY);

            brick->SetPosition({ posX, posY });
            m_bricks.push_back(std::move(brick));
        }
    }
}

void GameLevel::ResetLevel()
{
    m_bricks.clear();
    m_countBrickUnbrickable = 0;
}

void GameLevel::NextLevel()
{
    ResetLevel();
    if (m_ball->GetRemainingLives() <= GameConfig::BALL_INITIAL_LIVES) m_ball->AddLives(1);
    GenerateBricks(randomRows(m_rng), randomCol(m_rng));

    m_paddle->Reset();
    m_ball->Reset();
}
