#include "ScoreLevel.h"
#include <string>

#include "../GameConfig.h"

#include "../../Engine/Input/InputManager.h"
#include "../../Engine/Audio/AudioManager.h"
#include "../../Engine/Graphics/Core/D3D11Renderer.h"
#include "../../Engine/Graphics/Cameras/Camera.h"
#include "../../Engine/Graphics/Shaders/FontShader.h" 
#include "../../Engine/Graphics/Resources/Font.h"

#include "../Text.h"

#include "../Game.h"

ScoreLevel::ScoreLevel(Game* game) : m_game(game)
{
}

void ScoreLevel::OnEnter()
{
   m_textTotalScore = std::make_unique<Text>(
       m_game->GetRenderer()->GetDevice(),
       m_game->GetRenderer()->GetDeviceContext(),
       32,
       m_game->GetFont(),
       "SCORE: " + std::to_string(m_game->GetTotalScore()),
       0.0f,
       100.0f,
       Text::Alignment::Center,
       DirectX::XMFLOAT3{ 1.0f, 1.0f, 0.0f }
   );

    m_textRestartGame = std::make_unique<Text>(
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        32,
        m_game->GetFont(),
        "Restart Game",
        0.0f,
        0.0f,
        Text::Alignment::Center,
        DirectX::XMFLOAT3{ 0.0f, 1.0f, 0.0f }
    );

    m_textQuitGame = std::make_unique<Text>(
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        32,
        m_game->GetFont(),
        "QUIT",
        0.0f,
        -100.0f,
        Text::Alignment::Center,
        DirectX::XMFLOAT3{ 1.0f, 1.0f, 1.0f }
    );

}

void ScoreLevel::OnExit()
{
    m_textTotalScore.reset();
    m_textRestartGame.reset();
    m_textQuitGame.reset();
}

void ScoreLevel::Update(float deltaTime)
{
    auto input = m_game->GetInput();

    // Handle menu navigation (Up/Down arrows)
    if (input->WasKeyDown(VK_UP) || input->WasKeyDown(VK_DOWN))
    {
        m_selectedOption = 1 - m_selectedOption; // Toggles between 0 and 1

        // Update text colors based on selection
        DirectX::XMFLOAT3 normalColor = { 1.0f, 1.0f, 1.0f };   // White

        m_textRestartGame->UpdateTextColor(m_selectedOption == 0 ? DirectX::XMFLOAT3{ 0.0f, 1.0f, 0.0f } : normalColor);
        m_textQuitGame->UpdateTextColor(m_selectedOption == 1 ? DirectX::XMFLOAT3{ 1.0f, 0.0f, 0.0f } : normalColor);
        
        m_game->GetAudioManager()->PlaySound(m_game->GetExeDirectory() + GameConfig::SFX_SELECT, 0.5f);
    }

    // Handle selection (Enter key)
    if (input->WasKeyDown(VK_RETURN))
    {
        if (m_selectedOption == 0) // Play Game
        {
            m_game->ChangeLevel("GameLevel");
        }
        else // Exit
        {
            PostQuitMessage(0);
        }
    }
}

void ScoreLevel::Render()
{
    // Get the necessary matrices and systems
    auto renderer = m_game->GetRenderer();
    auto textureShader = m_game->GetTextureShader();
    auto fontShader = m_game->GetFontShader();

    auto viewMatrix = m_game->GetCamera()->GetViewMatrix();
    auto orthoMatrix = renderer->GetOrthoMatrix();

    // Render text
    renderer->EnableAlphaBlending();

    if (m_textTotalScore)
    {
        m_textTotalScore->Render(renderer->GetDeviceContext());
        fontShader->Render(renderer->GetDeviceContext(), m_textTotalScore->GetIndexCount(), renderer->GetWorldMatrix(), viewMatrix, orthoMatrix, m_game->GetFont()->GetTexture(), m_textTotalScore->GetPixelColor());
    }

    if (m_textRestartGame)
    {
        m_textRestartGame->Render(renderer->GetDeviceContext());
        fontShader->Render(renderer->GetDeviceContext(), m_textRestartGame->GetIndexCount(), renderer->GetWorldMatrix(), viewMatrix, orthoMatrix, m_game->GetFont()->GetTexture(), m_textRestartGame->GetPixelColor());
    }

    if (m_textQuitGame)
    {
        m_textQuitGame->Render(renderer->GetDeviceContext());
        fontShader->Render(renderer->GetDeviceContext(), m_textQuitGame->GetIndexCount(), renderer->GetWorldMatrix(), viewMatrix, orthoMatrix, m_game->GetFont()->GetTexture(), m_textQuitGame->GetPixelColor());
    }

    renderer->DisableAlphaBlending();
}
