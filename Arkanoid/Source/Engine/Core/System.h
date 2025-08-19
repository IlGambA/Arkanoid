////////////////////////////////////////////////////////////////////////////////
// Filename: System.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <memory>
#include <string>

// Forward declarations
class InputManager;
class Game;

class System
{
public:
    // The constructor now handles initialization.
    System(HINSTANCE hInstance);
    ~System();

    // Main application loop
    void Run();

    void OnResize(int newWidth, int newHeight);

    // Windows message handler
    LRESULT CALLBACK MessageHandler(HWND, UINT, WPARAM, LPARAM);

private:
    // Frame processing logic
    bool Frame();
    // Window creation logic
    void InitializeWindows(int& screenWidth, int& screenHeight);

private:
    std::wstring m_applicationName;
    HINSTANCE m_hInstance;
    HWND m_hwnd;

    //timer
    LARGE_INTEGER m_frequency;
    LARGE_INTEGER m_lastFrameTime;
    float m_deltaTime;

    // Smart pointers for automatic memory management.
    std::unique_ptr<InputManager> m_input;
    std::unique_ptr<Game> m_game;

};

// Global pointer for the WndProc callback function.
static System* g_applicationHandle = nullptr;