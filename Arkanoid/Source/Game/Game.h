////////////////////////////////////////////////////////////////////////////////
// Filename: Game.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <memory>
#include <directxmath.h>

// Forward declarations 
class D3D11Renderer;
class Camera;
class FontShader;
class ColorShader;
class TextureShader;
class Font;
class Text;
class InputManager;

class QuadModel;
class CircleModel;
class GameObject;
class Paddle;
class Ball;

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

private:
    // Renders the graphics for the current frame.
    bool Render();

    void RenderGameObject(GameObject* gameObject, DirectX::XMMATRIX viewMatrix, DirectX::XMMATRIX orthoMatrix);
    void HandleCollisions();
    void HandleBallLaunch();


    // A non-owning pointer to the input manager. The System class owns it.
    InputManager* m_input;

    // Smart pointers for all engine components.
    std::unique_ptr<D3D11Renderer> m_d3dRenderer;
    std::unique_ptr<Camera> m_camera;
    
    std::unique_ptr<FontShader> m_fontShader;
    std::unique_ptr<ColorShader> m_colorShader;
    std::unique_ptr<TextureShader> m_textureShader;
    
    std::unique_ptr<Font> m_font;
    std::unique_ptr<Text> m_textString1;
    std::unique_ptr<Text> m_textString2;

    std::shared_ptr<QuadModel> m_quadModel;
    std::shared_ptr<CircleModel> m_circleModel;

    std::unique_ptr<Paddle> m_paddle;
    std::unique_ptr<Ball> m_ball;

    DirectX::XMINT2 m_screenDimension;

};