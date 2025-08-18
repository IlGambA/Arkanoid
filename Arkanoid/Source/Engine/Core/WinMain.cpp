////////////////////////////////////////////////////////////////////////////////
// Filename: WinMain.cpp
////////////////////////////////////////////////////////////////////////////////
#include "System.h"
#include <stdexcept>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR pScmdline, int iCmdshow)
{
    try
    {
        // Create the system object. Its constructor handles all initialization.
        // If initialization fails, it will throw an exception.
        auto system = std::make_unique<System>(hInstance);

        // Run the main loop.
        system->Run();
    }
    catch (const std::runtime_error& e)
    {
        // Catch any exceptions thrown during initialization or runtime.
        MessageBoxA(nullptr, e.what(), "Fatal Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    return 0;
}