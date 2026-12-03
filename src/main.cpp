#include "raylib.h"
#include "../include/config.h"
#include "../include/stadium.h"
#include "../include/ui.h"
#include <math.h>
#include <stdio.h>

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

// Definisi Variabel Global
GameState currentState = STATE_MENU;
GameSettings settings;
Camera3D camera;

Vector3 playerPos = { 0.0f, 1.0f, 0.0f };
Vector3 ballPos   = { 2.0f, 0.45f, 0.0f };
Vector3 ballVel   = { 0.0f, 0.0f, 0.0f };
float matchTimer  = 0.0f;
char lastAction[32] = "SIAP MAIN";

static void UpdateGameplay(void)
{
    float dt = GetFrameTime();
    matchTimer += dt;

    // Input Gerak (Keyboard + Tombol Sentuh)
    float moveX = 0.0f, moveZ = 0.0f;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)    || GuiButtonHold({ 95, 330, 60, 55 }, "ATAS", DARKGRAY))  moveZ -= 1.0f;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)  || GuiButtonHold({ 95, 450, 60, 55 }, "BAWAH", DARKGRAY)) moveZ += 1.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)  || GuiButtonHold({ 30, 390, 60, 55 }, "KIRI", DARKGRAY))  moveX -= 1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT) || GuiButtonHold({ 160, 390, 60, 55 }, "KANAN", DARKGRAY)) moveX += 1.0f;

    // Tombol Aksi Kanan
    bool isSprint  = IsKeyDown(KEY_LEFT_SHIFT) || GuiButtonHold({ 830, 320, 100, 50 }, "SPRINT", GOLD);
    bool doPass    = IsKeyPressed(KEY_K)       || GuiButton({ 720, 440, 95, 55 }, "UMPAN", BLUE, WHITE);
    bool doThrough = IsKeyPressed(KEY_L)       || GuiButton({ 735, 365, 95, 50 }, "TEROBOS", DARKGREEN, WHITE);
    bool doShoot   = IsKeyPressed(KEY_SPACE)   || GuiButton({ 830, 415, 100, 75 }, "SHOOT", RED, WHITE);

    float speed = isSprint ? 16.0f : 10.0f;
    playerPos.x += moveX * speed * dt;
    playerPos.z += moveZ * speed * dt;

    float dx = ballPos.x - playerPos.x;
    float dz = ballPos.z - playerPos.z;
    float dist = sqrtf(dx * dx + dz * dz);

    if (dist < 1.8f)
    {
        if (moveX != 0 || moveZ != 0)
        {
            ballPos.x = playerPos.x + moveX * 1.3f;
            ballPos.z = playerPos.z + moveZ * 1.3f;
        }
        if (doShoot)
        {
            ballVel = { 38.0f, 4.5f, moveZ * 12.0f };
            sprintf(lastAction, "TENDANGAN KERAS!");
        }
        else if (doPass)
        {
            ballVel = { 20.0f, 0.0f, moveZ * 10.0f };
            sprintf(lastAction, "UMPAN PENDEK");
        }
        else if (doThrough)
        {
            ballVel = { 28.0f, 0.0f, moveZ * 14.0f };
            sprintf(lastAction, "UMPAN TEROBOSAN");
        }
    }

    // Fisika Bola
    ballPos.x += ballVel.x * dt;
    ballPos.y += ballVel.y * dt;
    ballPos.z += ballVel.z * dt;
    ballVel.x *= 0.96f;
    ballVel.z *= 0.96f;
    if (ballPos.y > 0.45f) ballVel.y -= 15.0f * dt;
    else { ballPos.y = 0.45f; ballVel.y = 0.0f; }

    // Update Kamera
    if (settings.dynamicCam)
    {
        camera.position = { ballPos.x * 0.6f, 48.0f, ballPos.z * 0.6f + 52.0f };
        camera.target   = { ballPos.x, 0.0f, ballPos.z };
    }
    else
    {
        camera.position = { 0.0f, 82.0f, 85.0f };
        camera.target   = { 0.0f, 0.0f, 0.0f };
    }

    DrawGameplayHUD();
}

static void Frame(void)
{
    BeginDrawing();
    DrawStadium3D();

    if (currentState == STATE_MENU)
        DrawSettingsMenu();
    else
        UpdateGameplay();

    EndDrawing();
}

int main(void)
{
    InitWindow(960, 540, "Liga Indonesia 3D - GBT");
    SetTargetFPS(settings.targetFps);

    camera.position   = { 0.0f, 82.0f, 85.0f };
    camera.target     = { 0.0f, 0.0f, 0.0f };
    camera.up         = { 0.0f, 1.0f, 0.0f };
    camera.fovy       = 55.0f;
    camera.projection = CAMERA_PERSPECTIVE;

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(Frame, 0, 1);
#else
    while (!WindowShouldClose()) Frame();
#endif

    CloseWindow();
    return 0;
}
