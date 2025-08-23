////////////////////////////////////////////////////////////////////////////////
// Filename: Game.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <memory>
#include <directxmath.h>
#include <vector>
#include <map>

// Forward declarations 
class D3D11Renderer;
class Camera;
class FontShader;
class ColorShader;
class TextureShader;
class HolographicShader;
class Font;
class Texture;
class InputManager;
class QuadModel;
class CircleModel;
class BaseLevel;
class AudioManager;

// Windows-specific forward declaration
struct HWND__;
typedef HWND__* HWND;

class Game
{
public:
    Game(HWND hwnd, InputManager* input, int screenWidth, int screenHeight);
    ~Game(); // All resources are managed by smart pointers.

    // Executes the logic for a single frame.
    bool Frame(float deltaTime);

    void OnResize(int newWidth, int newHeight);

    // --- Scene Management ---
    void ChangeLevel(const std::string& levelName);

    // --- Public Getters for Global Systems ---
    InputManager* GetInput() { return m_input; }
    D3D11Renderer* GetRenderer() { return m_d3dRenderer.get(); }
    Camera* GetCamera() { return m_camera.get(); }
    FontShader* GetFontShader() { return m_fontShader.get(); }
    ColorShader* GetColorShader() { return m_colorShader.get(); }
    TextureShader* GetTextureShader() { return m_textureShader.get(); }
    Texture* GetNoiseTexture() { return m_textureNoise.get(); }
    HolographicShader* GetHolographicShader() const { return m_holographicShader.get(); }
    Font* GetFont() { return m_font.get(); }
    std::shared_ptr<QuadModel> GetSharedQuadModel() { return m_quadModel; }
    std::shared_ptr<CircleModel> GetSharedCircleModel() { return m_circleModel; }
    
    int GetTotalScore() { return m_totalScore; }
    void SetTotalScore(int totalScore) { m_totalScore = totalScore; }
    float GetTotalTime() const { return m_totalTime; };

    AudioManager* GetAudioManager() { return m_audioManager.get(); }
    std::string GetExeDirectory();
private:
    // Renders the graphics for the current frame.
    void Render();

    // A non-owning pointer to the input manager. The System class owns it.
    InputManager* m_input;

    // Smart pointers for all engine components.
    std::unique_ptr<D3D11Renderer> m_d3dRenderer;
    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<FontShader> m_fontShader;
    std::unique_ptr<ColorShader> m_colorShader;
    std::unique_ptr<TextureShader> m_textureShader;    
    std::unique_ptr<Texture> m_textureNoise;
    std::unique_ptr<HolographicShader> m_holographicShader;
    std::unique_ptr<Font> m_font;
    std::shared_ptr<QuadModel> m_quadModel;
    std::shared_ptr<CircleModel> m_circleModel;

    DirectX::XMINT2 m_screenDimension;
    int m_totalScore;

    // Scene management
    std::map<std::string, std::unique_ptr<BaseLevel>> m_scenes;
    BaseLevel* m_currentScene = nullptr;
    
    std::unique_ptr<AudioManager> m_audioManager;
    
    float m_totalTime;
};