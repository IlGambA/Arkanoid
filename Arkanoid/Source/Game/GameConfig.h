////////////////////////////////////////////////////////////////////////////////
// Filename: Gameconfig.h
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <directxmath.h>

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

}