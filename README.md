# Arkanoid - Graphics Programming Project

This repository contains a clone of the classic Arkanoid game, developed in C++ and DirectX 11 as a project for the Graphics Programming course. The game implements modern architecture, shader-based rendering, and an advanced audio system through FMOD library integration.

## Key Features

### Graphics and Rendering

- **DirectX 11 Rendering Engine**: The core of the project is a custom renderer based on D3D11, which handles device initialization, swap chain, render targets, and rendering states.

- **Shader-Based Rendering (HLSL)**: All graphics are managed through HLSL 5.0 shaders, including shaders for solid color objects, textured objects, and text rendering.

- **Holographic Effect for Bricks**: Bricks don't simply disappear, but use a special holographic shader that creates a dissolve effect based on a noise texture (Perlin noise).

- **Instanced Rendering**: To efficiently render a large number of bricks, the game uses instanced rendering. Each brick's data (position, color, dissolve state) is sent to the GPU in a single buffer, minimizing draw calls.

- **Particle System**: The ball leaves a particle trail to enhance visual impact and give a sense of speed, managed through a simple particle system with additive blending.

- **Aspect Ratio Management**: The renderer maintains a virtual aspect ratio (1600x900) independent of window resolution, adding black bars (letterboxing/pillarboxing) when necessary to avoid distortions.

- **Text Rendering**: Text is rendered using a font texture and description file (.fnt), allowing clean and performant rendering of scores, lives, and on-screen messages.

### Gameplay

- **Classic Arkanoid Mechanics**: Includes paddle movement, ball launching, and brick destruction.

- **Advanced Ball Physics**: The ball's bounce angle on the paddle depends on the impact point, giving the player greater control over trajectory.

- **Procedural Level Generation**: For each new level (or at the start of a new game), brick layout is procedurally generated with random number of rows and columns (within defined limits).

- **Different Brick Types**:
  - **Normal**: Destroyed with one hit
  - **Double Life**: Require two hits to be destroyed and change color after the first hit
  - **Indestructible**: Cannot be destroyed and serve as fixed obstacles

- **Scoring and Lives System**: Player gains points for each destroyed brick and loses a life if the ball exits the screen. Game ends when lives are exhausted.

### Audio (FMOD)

- **FMOD Core API Integration**: The audio system is managed through a custom AudioManager that encapsulates FMOD functionality.
  
  *Note: This class was reused and adapted from a previous project for the Sound Programming course.*

- **In-Memory (Sample) and Streaming Audio**: The audio manager distinguishes between sound effects (SFX), loaded entirely in memory for instant playback, and background music (BGM), loaded as streams to reduce RAM usage.

- **Dynamic Sound Effects**: Sound effects are present for ball collisions (with walls, paddle, and bricks), for destroying different brick types, and for losing a life.

- **Background Music**: A musical track accompanies gameplay, set to loop.

## Software Architecture

- **Scene Structure**: Game flow is managed by a scene system (MainMenuLevel, GameLevel, ScoreLevel), which allows separation of main menu logic, gameplay, and final screen.

- **Modern Resource Management**: The code makes extensive use of smart pointers (`std::unique_ptr`, `std::shared_ptr`) and `wrl::ComPtr` for automatic memory management and DirectX COM resources.

- **Centralized Configuration**: All main game parameters (speed, dimensions, colors, file paths) are defined in the `GameConfig.h` file for easy modification and balancing.

## Game Controls

### Main Menu / Score Screen
- **UP ARROW / DOWN ARROW**: Navigate between menu options
- **ENTER**: Select highlighted option

### In Game
- **LEFT ARROW / RIGHT ARROW**: Move paddle
- **SPACE**: Launch ball at level start or after losing a life
- **ESC**: Close application at any time

## Technical Requirements

- DirectX 11
- FMOD Core API
- C++17 compatible compiler
- Visual Studio (recommended)

## Building the Project

1. Clone the repository
2. Open the solution file in Visual Studio
3. Build and run