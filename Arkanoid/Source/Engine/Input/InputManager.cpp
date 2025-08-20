////////////////////////////////////////////////////////////////////////////////
// Filename: InputManager.cpp
////////////////////////////////////////////////////////////////////////////////
#include "InputManager.h"

// The constructor initializes all keys to the 'released' state (false).
InputManager::InputManager()
{
    m_keys.fill(false);
}

void InputManager::Frame()
{
    m_lastKeys = m_keys;
}

// Sets the state of a key to 'pressed' (true).
void InputManager::KeyDown(unsigned int key)
{
    // Ensure the key code is within the valid range before accessing the array.
    if (key < m_keys.size())
    {
        m_keys[key] = true;
    }
}

// Sets the state of a key to 'released' (false).
void InputManager::KeyUp(unsigned int key)
{
    // Ensure the key code is within the valid range.
    if (key < m_keys.size())
    {
        m_keys[key] = false;
    }
}

// Returns the current state of a key. This method is const because it
// does not modify the state of the InputManager.
bool InputManager::IsKeyDown(unsigned int key) const
{
    // Ensure the key code is within the valid range.
    if (key < m_keys.size())
    {
        return m_keys[key];
    }
    return false;
}

bool InputManager::WasKeyDown(unsigned int key) const
{
    return m_keys[key] && !m_lastKeys[key];
}
