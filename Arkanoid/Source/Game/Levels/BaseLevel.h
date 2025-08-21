////////////////////////////////////////////////////////////////////////////////
// Filename: Game.h
////////////////////////////////////////////////////////////////////////////////

#pragma once

// Forward declarations
class Game; 

class BaseLevel
{
public:
    virtual ~BaseLevel() = default;

    // Called when the scene is first created or becomes active.
    virtual void OnEnter() = 0;

    // Called when the scene is no longer active.
    virtual void OnExit() = 0;

    // Handles all logic updates for the scene.
    virtual void Update(float deltaTime) = 0;

    // Handles all rendering for the scene.
    virtual void Render() = 0;

protected:
    // A pointer back to the main Game class, allowing scenes to request a scene change.
    Game* m_game = nullptr;
};