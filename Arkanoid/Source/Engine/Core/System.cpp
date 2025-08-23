////////////////////////////////////////////////////////////////////////////////
// Filename: System.cpp
////////////////////////////////////////////////////////////////////////////////
#include "System.h"
#include "../Input/InputManager.h"
#include "../../Game/Game.h"
#include "../../Game/GameConfig.h"
#include  <stdexcept>
#include "../../../../resource.h" 

System::System(HINSTANCE hInstance)
    : 
    m_applicationName(L"Arkanoid"),
    m_hInstance(hInstance),
    m_hwnd(nullptr)
{
    // Set the global application handle for the WndProc.
    g_applicationHandle = this;

    int screenWidth = 0;
    int screenHeight = 0;
    InitializeWindows(screenWidth, screenHeight);

    // Create the input manager. std::make_unique handles the allocation.
    m_input = std::make_unique<InputManager>();

    // Create the game class. This will in turn create the renderer and other components.
    // The constructor of Game will handle all necessary initializations.
    m_game = std::make_unique<Game>(m_hwnd, m_input.get(), screenWidth, screenHeight);

    // Initialize the high-resolution timer.
    if (!QueryPerformanceFrequency(&m_frequency))
    {
        // This should not happen on a modern system.
        throw std::runtime_error("High-resolution performance counter not supported.");
    }
    // Get the initial time for the first frame.
    QueryPerformanceCounter(&m_lastFrameTime);

}

// The destructor is now responsible for cleanup.
// For smart pointers, this happens automatically. We just need to handle window cleanup.
System::~System()
{
    // Show the mouse cursor.
    ShowCursor(true);

    // If in fullscreen, switch back to windowed mode.
    if (GameConfig::FULL_SCREEN)
    {
        ChangeDisplaySettings(nullptr, 0);
    }

    // Remove the window.
    DestroyWindow(m_hwnd);
    m_hwnd = nullptr;

    // Remove the application instance.
    UnregisterClass(m_applicationName.c_str(), m_hInstance);
    m_hInstance = nullptr;

    // Release the pointer to this class.
    g_applicationHandle = nullptr;
}

void System::Run()
{
    MSG msg{};

    // Loop until there is a quit message from the window or the user.
    bool done = false;
    while (!done)
    {
        // Handle the windows messages.
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        // If windows signals to end the application then exit out.
        if (msg.message == WM_QUIT)
        {
            done = true;
        }
        else
        {
            // Otherwise do the frame processing.
            if (!Frame())
            {
                done = true;
            }
        }
    }
}

bool System::Frame()
{
    // --- deltaTime ---
    LARGE_INTEGER currentTime;
    QueryPerformanceCounter(&currentTime); // Get current time

    // Calculate the tick difference between the current frame and the previous one.
    long long ticksElapsed = currentTime.QuadPart - m_lastFrameTime.QuadPart;

    // tick to seconds
    m_deltaTime = static_cast<float>(ticksElapsed) / m_frequency.QuadPart;

    // Update the time of the last frame for the next calculation
    m_lastFrameTime = currentTime;

    // Check if the user pressed escape and wants to exit the application.
    if (m_input->IsKeyDown(VK_ESCAPE))
    {
        return false;
    }

    bool continueRunning = m_game->Frame(m_deltaTime);
    m_input->Frame();

    // Do the frame processing for the game.
    return continueRunning;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT umessage, WPARAM wparam, LPARAM lparam)
{
    System* systemPtr = nullptr;

    // Al primo messaggio (prima che la finestra sia completamente creata),
    // recuperiamo il puntatore a 'System' passato da CreateWindowEx.
    if (umessage == WM_NCCREATE)
    {
        CREATESTRUCT* createStruct = reinterpret_cast<CREATESTRUCT*>(lparam);
        systemPtr = static_cast<System*>(createStruct->lpCreateParams);
        // Salviamo il puntatore nei dati utente della finestra per i messaggi futuri.
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(systemPtr));
    }
    else
    {
        // Per tutti i messaggi successivi, recuperiamo il puntatore salvato.
        systemPtr = reinterpret_cast<System*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    }

    // Se abbiamo un puntatore valido, inoltriamo il messaggio alla nostra classe.
    if (systemPtr)
    {
        return systemPtr->MessageHandler(hwnd, umessage, wparam, lparam);
    }

    // Altrimenti, usiamo il gestore di default.
    return DefWindowProc(hwnd, umessage, wparam, lparam);
}

LRESULT CALLBACK System::MessageHandler(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam)
{
    switch (umsg)
    {
    case WM_SIZE:
    {
        // Ignora il resize quando la finestra è minimizzata.
        if (wparam != SIZE_MINIMIZED)
        {
            // Recupera le nuove dimensioni dell'area client.
            int width = LOWORD(lparam);
            int height = HIWORD(lparam);
            OnResize(width, height);
        }
        return 0;
    }
    case WM_KEYDOWN:
    {
        m_input->KeyDown(static_cast<unsigned int>(wparam));
        return 0;
    }
    case WM_KEYUP:
    {
        m_input->KeyUp(static_cast<unsigned int>(wparam));
        return 0;
    }
    case WM_CLOSE:
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
    {
        return DefWindowProc(hwnd, umsg, wparam, lparam);
    }
    }
}

void System::InitializeWindows(int& screenWidth, int& screenHeight)
{
    WNDCLASSEX wc;
    DEVMODE dmScreenSettings;
    int posX, posY;
    int windowWidth, windowHeight;
    DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;

    wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = m_hInstance;
    wc.hIcon = LoadIcon(m_hInstance, MAKEINTRESOURCE(IDI_ICON1));
    wc.hIconSm = LoadIcon(m_hInstance, MAKEINTRESOURCE(IDI_ICON1));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = m_applicationName.c_str();
    wc.cbSize = sizeof(WNDCLASSEX);

    RegisterClassEx(&wc);

    if (GameConfig::FULL_SCREEN)
    {
        screenWidth = GetSystemMetrics(SM_CXSCREEN);
        screenHeight = GetSystemMetrics(SM_CYSCREEN);
        memset(&dmScreenSettings, 0, sizeof(dmScreenSettings));
        dmScreenSettings.dmSize = sizeof(dmScreenSettings);
        dmScreenSettings.dmPelsWidth = (unsigned long)screenWidth;
        dmScreenSettings.dmPelsHeight = (unsigned long)screenHeight;
        dmScreenSettings.dmBitsPerPel = 32;
        dmScreenSettings.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;
        ChangeDisplaySettings(&dmScreenSettings, CDS_FULLSCREEN);
        posX = posY = 0;
    }
    else
    {
        // 1. Definisci le dimensioni desiderate per l'AREA CLIENT
        screenWidth = GameConfig::WINDOW_WIDTH;
        screenHeight = GameConfig::WINDOW_HEIGHT;

        // 2. Calcola le dimensioni totali della finestra (inclusi i bordi)
        RECT windowRect = { 0, 0, screenWidth, screenHeight };
        AdjustWindowRect(&windowRect, style, FALSE);
        windowWidth = windowRect.right - windowRect.left;
        windowHeight = windowRect.bottom - windowRect.top;

        // 3. Calcola la posizione della finestra in base alla configurazione
        if (GameConfig::WINDOW_POS_X == -1)
        {
            // Centra orizzontalmente
            posX = (GetSystemMetrics(SM_CXSCREEN) - windowWidth) / 2;
        }
        else
        {
            posX = GameConfig::WINDOW_POS_X;
        }

        if (GameConfig::WINDOW_POS_Y == -1)
        {
            // Centra verticalmente
            posY = (GetSystemMetrics(SM_CYSCREEN) - windowHeight) / 2;
        }
        else
        {
            posY = GameConfig::WINDOW_POS_Y;
        }
    }

    // Crea la finestra, passando 'this' come ultimo parametro.
    m_hwnd = CreateWindowEx(WS_EX_APPWINDOW, m_applicationName.c_str(), m_applicationName.c_str(), style, posX, posY, screenWidth, screenHeight, NULL, NULL, m_hInstance, this);

    ShowWindow(m_hwnd, SW_SHOW);
    SetForegroundWindow(m_hwnd);
    SetFocus(m_hwnd);

    if (GameConfig::FULL_SCREEN)
        ShowCursor(false);
    else
        ShowCursor(true);
}

void System::OnResize(int newWidth, int newHeight)
{
    if (m_game)
    {
        m_game->OnResize(newWidth, newHeight);
    }
}

