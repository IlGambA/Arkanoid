////////////////////////////////////////////////////////////////////////////////
// Filename: MainMenuLevel.cpp
////////////////////////////////////////////////////////////////////////////////

#include "MainMenuLevel.h"
#include <string>

#include "../GameConfig.h"

#include "../../Engine/Input/InputManager.h"
#include "../../Engine/Audio/AudioManager.h"

#include "../../Engine/Graphics/Core/D3D11Renderer.h"
#include "../../Engine/Graphics/Cameras/Camera.h"
#include "../../Engine/Graphics/Shaders/FontShader.h" 
#include "../../Engine/Graphics/Shaders/TextureShader.h" 
#include "../../Engine/Graphics/Resources/Font.h"
#include "../../Engine/Graphics/Models/QuadModel.h"

#include "../Text.h"
#include "../GameObject/GameObject.h"
#include "../Game.h"

MainMenuLevel::MainMenuLevel(Game* game) : m_game{ game }
{
}

void MainMenuLevel::OnEnter()
{
    m_textStartGame = std::make_unique<Text>(
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        32,
        m_game->GetFont(),
        "Play Game",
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

    m_title = std::make_unique<GameObject>(
        m_game->GetSharedQuadModel(),
        m_game->GetRenderer()->GetDevice(),
        m_game->GetRenderer()->GetDeviceContext(),
        m_game->GetExeDirectory() + "Assets/Textures/title.png",
        DirectX::XMFLOAT2{ 0.0f, 200.0f },
        DirectX::XMFLOAT2{ 512.0f, 128.0f }
    );

}

void MainMenuLevel::OnExit()
{
    m_textStartGame.reset();
    m_textQuitGame.reset();
    m_title.reset();       
}

void MainMenuLevel::Update(float deltaTime)
{
    auto input = m_game->GetInput();

    // Handle menu navigation (Up/Down arrows)
    if (input->WasKeyDown(VK_UP) || input->WasKeyDown(VK_DOWN))
    {
        m_selectedOption = 1 - m_selectedOption; // Toggles between 0 and 1

        // Update text colors based on selection
        DirectX::XMFLOAT3 normalColor = { 1.0f, 1.0f, 1.0f };   // White

        m_textStartGame->UpdateTextColor(m_selectedOption == 0 ? DirectX::XMFLOAT3{ 0.0f, 1.0f, 0.0f } : normalColor);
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

void MainMenuLevel::Render()
{
    // Get the necessary matrices and systems
    auto renderer = m_game->GetRenderer();
    auto textureShader = m_game->GetTextureShader();
    auto fontShader = m_game->GetFontShader();

    auto viewMatrix = m_game->GetCamera()->GetViewMatrix();
    auto orthoMatrix = renderer->GetOrthoMatrix();

    // --- Render Scene Objects ---

    if (m_title)
    {
        m_title->Render(renderer->GetDeviceContext());
        textureShader->Render(renderer->GetDeviceContext(), m_title->GetIndexCount(), m_title->GetWorldMatrix(), viewMatrix, orthoMatrix, m_title->GetTexture()->GetTexture());
    }

    // Render text
    renderer->EnableAlphaBlending();

    if (m_textStartGame)
    {
        m_textStartGame->Render(renderer->GetDeviceContext());
        fontShader->Render(renderer->GetDeviceContext(), m_textStartGame->GetIndexCount(), renderer->GetWorldMatrix(), viewMatrix, orthoMatrix, m_game->GetFont()->GetTexture(), m_textStartGame->GetPixelColor());
    }
    if (m_textQuitGame)
    {
        m_textQuitGame->Render(renderer->GetDeviceContext());
        fontShader->Render(renderer->GetDeviceContext(), m_textQuitGame->GetIndexCount(), renderer->GetWorldMatrix(), viewMatrix, orthoMatrix, m_game->GetFont()->GetTexture(), m_textQuitGame->GetPixelColor());
    }

    renderer->DisableAlphaBlending();
}