////////////////////////////////////////////////////////////////////////////////
// Filename: Gameconfig.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <directxmath.h>
#include <string>

namespace GameConfig
{
    //-----------------------------------------------------------------------------
    // System Settings
    //-----------------------------------------------------------------------------
    constexpr bool FULL_SCREEN = false;
    constexpr bool VSYNC_ENABLED = true;
    constexpr int WINDOW_WIDTH = 1920;
    constexpr int WINDOW_HEIGHT = 1080;
    constexpr int WINDOW_POS_X = -1;
    constexpr int WINDOW_POS_Y = -1;
    constexpr float VIRTUAL_WIDTH = 1600.0f;
    constexpr float VIRTUAL_HEIGHT = 900.0f;
    //-----------------------------------------------------------------------------
    // Graphics Settings
    //-----------------------------------------------------------------------------
    constexpr float SCREEN_DEPTH = 1000.0f;
    constexpr float SCREEN_NEAR = 0.3f;


    //-----------------------------------------------------------------------------
    // Gameplay - Paddle
    //-----------------------------------------------------------------------------
    constexpr DirectX::XMFLOAT2 PADDLE_SIZE(
        { 
            200.0f, //X size
            25.0f   //Y size
        }
    );
    
    constexpr DirectX::XMFLOAT2 PADDLE_POSITION(
        {
            0,                          //X size
            -VIRTUAL_HEIGHT / 2 + 100   //Y size
        }
    );

    constexpr DirectX::XMFLOAT4 PADDLE_COLOR (
        { 
            1.0f,   //R
            0.0f,   //G
            0.0f,   //B
            1.0f    //Alpha
        }
    );
    constexpr float PADDLE_SPEED = 600.0f;
    constexpr float PADDLE_MAX_BOUNCE_ANGLE = 60.0f;

    //-----------------------------------------------------------------------------
    // Gameplay - Ball
    //-----------------------------------------------------------------------------
    constexpr float BALL_SIZE = 40.0f;
    constexpr DirectX::XMFLOAT2 BALL_INITIAL_VELOCITY = { 100.0f, 600.0f };
    constexpr int BALL_INITIAL_LIVES = 3;

    //-----------------------------------------------------------------------------
    // Gameplay - Brick
    //-----------------------------------------------------------------------------
    constexpr DirectX::XMFLOAT2 BRICK_SIZE(
        {
            150.0f, //X size
            25.0f   //Y size
        }
    );

    //-----------------------------------------------------------------------------
    // Gameplay - Audio
    //-----------------------------------------------------------------------------
    constexpr char BGM_GAMELEVEL[] = "./Assets/Sounds/bgmusic.wav";
    constexpr char SFX_SELECT[] = "./Assets/Sounds/select.wav";

    constexpr char SFX_BOUNCE_BALL[] = "./Assets/Sounds/bounce_ball.wav";
    constexpr char SFX_DEATH_BALL[] = "./Assets/Sounds/death_ball.wav";
    constexpr char SFX_DESTROYED_BRICK[] = "./Assets/Sounds/brick_destroyed.wav";
    constexpr char SFX_DOUBLE_BRICK[] = "./Assets/Sounds/brick_double.wav";
    constexpr char SFX_UNBRICKABLE_BRICK[] = "./Assets/Sounds/brick_unbrickable.wav";

    //-----------------------------------------------------------------------------
    // Generate Blocks
    //-----------------------------------------------------------------------------
    constexpr int MIN_BRICK_ROWS = 2;
    constexpr int MAX_BRICK_ROWS = 10;
    constexpr int MIN_BRICK_COLS = 3;
    constexpr int MAX_BRICK_COLS = 10;

    // Space in pixels from the top edge of the screen to the first row of bricks
    constexpr float GRID_MARGIN_TOP = 100.0f;
    // Percentage of the screen width that the grid should occupy (0.0 to 1.0)
    constexpr float GRID_HORIZONTAL_COVERAGE = 0.9f;
    // Percentage of the screen height that the grid should occupy (0.0 to 1.0)
    constexpr float GRID_VERTICAL_COVERAGE = 0.5f;
    // Brick proportions (Width = Height * AspectRatio)
    constexpr float BRICK_ASPECT_RATIO = 3.0f;
    // Maximum size a brick can reach, to prevent it from becoming huge
    constexpr float MAX_BRICK_WIDTH = 120.0f;
    // Percentage of a brick's "slot" dedicated to spacing (0.0 to 1.0)
    constexpr float PADDING_RATIO = 0.15f;

}