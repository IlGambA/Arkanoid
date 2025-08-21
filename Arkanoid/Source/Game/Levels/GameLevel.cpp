#include "GameLevel.h"

#include "../GameConfig.h"
#include "../Game.h"

#include "../../Engine/Graphics/Core/D3D11Renderer.h"
#include "../../Engine/Graphics/Cameras/Camera.h"
#include "../../Engine/Graphics/Shaders/FontShader.h" 
#include "../../Engine/Graphics/Shaders/ColorShader.h" 
#include "../../Engine/Graphics/Shaders/TextureShader.h" 
#include "../../Engine/Graphics/Resources/Font.h"

#include "../../Engine/Graphics/Models/QuadModel.h"
#include "../../Engine/Graphics/Models/CircleModel.h"

#include "../Effects/ParticleSystem.h"

#include "../../Engine/Input/InputManager.h"

#include "../Text.h"

#include "../GameObject/Paddle.h"
#include "../GameObject/Ball.h"
#include "../GameObject/Bricks/Brick.h"
#include "../GameObject/Bricks/BrickUnbrickable.h"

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

GameLevel::GameLevel(Game* game): m_game { game }, m_totalScore{ 0 }, m_countBrickUnbrickable {0}, m_trailEmitTimer{0.0f}
{
    std::random_device rd;
    m_rng.seed(rd());
}

std::uniform_int_distribution<int> randomRows(GameConfig::MIN_BRICK_ROWS, GameConfig::MAX_BRICK_ROWS);
std::uniform_int_distribution<int> randomCol(GameConfig::MIN_BRICK_COLS, GameConfig::MAX_BRICK_COLS);

void GameLevel::OnEnter()
{
    m_totalScore = 0;
    ResetLevel();

    //Text to show
    std::string text1 = m_game->GetRenderer()->GetVideoCardInfo();

    // Create and initialize text object.
    m_textString1 = std::make_unique<Text>(
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        32,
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
        "./Assets/Textures/paddle.png"
    );

    //BALL
    m_ball = std::make_unique<Ball>(
        m_game->GetSharedCircleModel(),
        DirectX::XMFLOAT4({ 1,1,1,1 })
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

    GenerateBricks(randomRows(m_rng), randomCol(m_rng));
}

void GameLevel::OnExit()
{
    m_textString1.reset();
    m_textBallLives.reset();
    m_textTotalScore.reset();

    m_paddle.reset();
    m_ball.reset();
    m_ballTrail.reset();

    for (auto& brick : m_bricks)
    {
        brick.reset();
    }
    m_bricks.clear();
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
    HandleCollisions();

    std::string currentScoreText = "SCORE: " + std::to_string(m_totalScore);
    m_textTotalScore->UpdateText(m_game->GetRenderer()->GetDeviceContext(), m_game->GetFont(), currentScoreText);

}

void GameLevel::Render()
{
    auto renderer = m_game->GetRenderer();
    auto textureShader = m_game->GetTextureShader();
    auto fontShader = m_game->GetFontShader();

    auto worldMatrix = renderer->GetWorldMatrix();
    auto viewMatrix = m_game->GetCamera()->GetViewMatrix();
    auto orthoMatrix = renderer->GetOrthoMatrix();

    // Prepare for 2D rendering: turn off the Z buffer and turn on alpha blending.
    renderer->TurnZBufferOff();
    renderer->EnableAlphaBlending();

    // Render Scene Object
    m_ballTrail->Render(
        renderer->GetDeviceContext(),
        m_game->GetColorShader(),
        viewMatrix,
        orthoMatrix
    );
    
    for (auto& brick : m_bricks)
    {
        RenderGameObject(brick.get(), viewMatrix, orthoMatrix);
    }
    
    RenderGameObject(m_paddle.get(), viewMatrix, orthoMatrix);
    RenderGameObject(m_ball.get(), viewMatrix, orthoMatrix);

    RenderText(m_textString1, worldMatrix, viewMatrix, orthoMatrix);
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

void GameLevel::HandleCollisions()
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

            switch (choice)
            {
            case 0:
                brick = std::make_unique<BrickUnbrickable>(m_game->GetSharedQuadModel(), DirectX::XMFLOAT4{0.5f,0.5f,0.5f,1});
                ++m_countBrickUnbrickable;
                break;

            default:
                brick = std::make_unique<Brick>(m_game->GetSharedQuadModel(), DirectX::XMFLOAT4({ 0,0,1,1 }));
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


