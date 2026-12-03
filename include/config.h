#ifndef CONFIG_H
#define CONFIG_H

#include "raylib.h"

// Ukuran Lapangan: 110 x 75 meter
const float HALF_L = 55.0f;
const float HALF_W = 37.5f;
const float LINE_T = 0.4f;
const float LINE_H = 0.08f;

enum GameState { STATE_MENU, STATE_PLAYING };
enum GraphicQuality { GFX_LOW = 0, GFX_MED = 1, GFX_HIGH = 2 };

struct GameSettings {
    int graphic = GFX_MED;       // 0: Rendah, 1: Sedang, 2: Tinggi
    int targetFps = 60;          // 60, 90, 120
    int matchMinutes = 6;        // 3, 6, 10 menit
    bool isNight = false;        // Siang / Malam
    bool dynamicCam = true;      // Kamera Ikuti Bola / Statis
};

// Variabel Global Bersama (didefinisikan di main.cpp)
extern GameState currentState;
extern GameSettings settings;
extern Camera3D camera;

extern Vector3 playerPos;
extern Vector3 ballPos;
extern Vector3 ballVel;
extern float matchTimer;
extern char lastAction[32];

#endif
