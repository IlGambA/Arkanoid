////////////////////////////////////////////////////////////////////////////////
// Filename: Game.cpp
////////////////////////////////////////////////////////////////////////////////
#include <string>
#include <filesystem>
#include "GameConfig.h"
#include "Game.h"

#include "../Engine/Graphics/Core/D3D11Renderer.h"
#include "../Engine/Graphics/Cameras/Camera.h"
#include "../Engine/Graphics/Shaders/FontShader.h" 
#include "../Engine/Graphics/Shaders/ColorShader.h" 
#include "../Engine/Graphics/Shaders/TextureShader.h" 
#include "../Engine/Graphics/Resources/Texture.h" 
#include "../Engine/Graphics/Shaders/HolographicShader.h"
#include "../Engine/Graphics/Resources/Font.h"
#include "../Engine/Graphics/Models/QuadModel.h"
#include "../Engine/Graphics/Models/CircleModel.h"
#include "../Engine/Input/InputManager.h"
#include "../Engine/Audio/AudioManager.h"

#include "Levels/MainMenuLevel.h"
#include "Levels/GameLevel.h"
#include "Levels/ScoreLevel.h"

using namespace DirectX;

Game::Game(HWND hwnd, InputManager* input, int screenWidth, int screenHeight)
    : 
    m_input{ input },
    m_screenDimension{ screenWidth,screenHeight }, 
    m_totalScore{ 0 },
    m_totalTime{ 0 }
{
    std::string basePath = GetExeDirectory();

    // Create and initialize the Direct3D renderer object.
    m_d3dRenderer = std::make_unique<D3D11Renderer>(screenWidth, screenHeight, GameConfig::VSYNC_ENABLED, hwnd, GameConfig::FULL_SCREEN, GameConfig::SCREEN_DEPTH, GameConfig::SCREEN_NEAR);
    auto d3dDevice = m_d3dRenderer->GetDevice();
    auto d3dDeviceContext = m_d3dRenderer->GetDeviceContext();

    // Create and initialize the camera object.
    m_camera = std::make_unique<Camera>();
    m_camera->SetPosition(0.0f, 0.0f, -10.0f);
    m_camera->UpdateViewMatrix(); // Initial calculation of the view matrix.

    // Create and initialize the font shader object.
    std::string fullPath = basePath + "Assets/Shaders/font.hlsl";
    std::wstring wFullPath(fullPath.begin(), fullPath.end());
    m_fontShader = std::make_unique<FontShader>(d3dDevice, hwnd, wFullPath);

    fullPath = basePath + "Assets/Shaders/color.hlsl";
    std::wstring wColorShaderFilename(fullPath.begin(), fullPath.end());
    m_colorShader = std::make_unique<ColorShader>(d3dDevice, hwnd, wColorShaderFilename);
    
    fullPath = basePath + "Assets/Shaders/texture.hlsl";
    std::wstring wTextureShaderFilename(fullPath.begin(), fullPath.end());
    m_textureShader = std::make_unique<TextureShader>(d3dDevice, hwnd, wTextureShaderFilename);

    fullPath = basePath + "Assets/Textures/perlin_noise.png";
    std::wstring wTextureNoiseFilename(fullPath.begin(), fullPath.end());
    m_textureNoise = std::make_unique<Texture>(d3dDevice, d3dDeviceContext, wTextureNoiseFilename);
   

    fullPath = basePath + "Assets/Shaders/holographic_brick.hlsl";
    std::wstring wTextureHoloShader(fullPath.begin(), fullPath.end());
    m_holographicShader = std::make_unique<HolographicShader>(d3dDevice, hwnd, wTextureHoloShader);

    // Create and initialize the font object.
    m_font = std::make_unique<Font>(d3dDevice, d3dDeviceContext, basePath + "Assets/Fonts/font.fnt", basePath + "Assets/Textures/font.png");
    
    //Audio
    m_audioManager = std::make_unique<AudioManager>();
    m_audioManager->Initialize();

    try
    {
        // LoadSound(filePath, isStreaming, isLooping)
        // Fx Sound
        m_audioManager->LoadSound(std::string(basePath + GameConfig::SFX_BOUNCE_BALL), false, false);
        m_audioManager->LoadSound(std::string(basePath + GameConfig::SFX_DEATH_BALL), false, false);
        m_audioManager->LoadSound(std::string(basePath + GameConfig::SFX_UNBRICKABLE_BRICK), false, false);
        m_audioManager->LoadSound(std::string(basePath + GameConfig::SFX_DOUBLE_BRICK), false, false);
        m_audioManager->LoadSound(std::string(basePath + GameConfig::SFX_DESTROYED_BRICK), false, false);
        m_audioManager->LoadSound(std::string(basePath + GameConfig::SFX_SELECT), false, false);

        // Background Music
        m_audioManager->LoadSound(std::string(basePath + GameConfig::BGM_GAMELEVEL), true, true);
    }
    catch (const std::exception& e)
    {
        MessageBoxA(hwnd, e.what(), "Audio File Error", MB_OK | MB_ICONERROR);
    }


    //Models
    m_quadModel = std::make_shared<QuadModel>(d3dDevice);
    m_circleModel = std::make_shared<CircleModel>(d3dDevice);


    m_scenes["MainMenuLevel"] = std::make_unique<MainMenuLevel>(this);
    m_scenes["GameLevel"] = std::make_unique<GameLevel>(this);
    m_scenes["ScoreLevel"] = std::make_unique<ScoreLevel>(this);

    ChangeLevel("MainMenuLevel");
}

Game::~Game() = default;

bool Game::Frame(float deltaTime)
{
    m_totalTime += deltaTime;

    if (m_audioManager)
    {
        m_audioManager->Update();
    }

    if (m_currentScene)
    {
        m_currentScene->Update(deltaTime);
    }
    Render();
    return true;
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

void Game::ChangeLevel(const std::string& levelName)
{
    auto it = m_scenes.find(levelName);
    if (it != m_scenes.end())
    {
        if (m_currentScene)
        {
            m_currentScene->OnExit();
        }
        m_currentScene = it->second.get();
        m_currentScene->OnEnter();
    }
}

std::string Game::GetExeDirectory()
{
    wchar_t path[MAX_PATH] = { 0 };
    GetModuleFileNameW(NULL, path, MAX_PATH);
    return std::filesystem::path(path).parent_path().string() + "\\";
}

void Game::Render()
{
    m_d3dRenderer->BeginScene(0.0f, 0.0f, 0.0f, 1.0f);

    // Render current scene
    if (m_currentScene)
    {
        m_currentScene->Render();
    }

    m_d3dRenderer->EndScene();

}