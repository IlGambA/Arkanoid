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

    //-----------------------------------------------------------------------------
    // Graphics Settings
    //-----------------------------------------------------------------------------
    constexpr float SCREEN_DEPTH = 1000.0f;
    constexpr float SCREEN_NEAR = 0.3f;

    //-----------------------------------------------------------------------------
    // Impostazioni del Mondo di Gioco Virtuale
    //-----------------------------------------------------------------------------
    // Tutta la logica di gioco opererà in questo spazio di coordinate fisso.
    // Questo garantisce che il gameplay sia consistente a qualsiasi risoluzione.
    constexpr float VIRTUAL_WIDTH = 1600.0f;
    constexpr float VIRTUAL_HEIGHT = 900.0f;
}