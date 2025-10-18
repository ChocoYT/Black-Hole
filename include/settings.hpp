#pragma once

// Screen Constants
constexpr int SCREEN_WIDTH  = 1600;
constexpr int SCREEN_HEIGHT = 900;
constexpr float ASPECT = SCREEN_WIDTH / SCREEN_HEIGHT;

constexpr int    FPS        = 120;
constexpr double FRAME_TIME = 1.0 / FPS;

constexpr int TEXTURE_DOWNSCALE = 2;

// Camera Constants
constexpr float CAMERA_FOV  = 76.0f;
constexpr float CAMERA_NEAR = 0.1f;
constexpr float CAMERA_FAR  = 1000.0f;

constexpr float CAMERA_MOVE_SPEED  = 100.0f;
constexpr float CAMERA_LOOK_SPEED  = 20.0f;
constexpr float CAMERA_SENSITIVITY = 10.0f;
