////////////////////////////////////////////////////////////////////////////////
// Filename: InputManager.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <array>

class InputManager
{
public:
    // Constructor initializes the key states.
    InputManager();
    ~InputManager() = default;

    void Frame();

    // Called by the system message handler to update key states.
    void KeyDown(unsigned int key);
    void KeyUp(unsigned int key);

    // Checks if a specific key is currently pressed.
    bool IsKeyDown(unsigned int key) const;
    bool WasKeyDown(unsigned int key) const;

private:
    std::array<bool, 256> m_keys;
    std::array<bool, 256> m_lastKeys;
};