#include "../include/ui.h"
#include "../include/config.h"
#include <stdio.h>

bool GuiButton(Rectangle rect, const char* text, Color bgColor, Color textColor)
{
    Vector2 touch = GetMousePosition();
    bool hover = CheckCollisionPointRec(touch, rect);
    bool pressed = hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

    DrawRectangleRec(rect, pressed ? DARKGRAY : (hover ? Fade(bgColor, 0.85f) : bgColor));
    DrawRectangleLinesEx(rect, 2, WHITE);

    int fontSize = 18;
    int textW = MeasureText(text, fontSize);
    DrawText(text, rect.x + (rect.width - textW) / 2, rect.y + (rect.height - fontSize) / 2, fontSize, textColor);
    return pressed;
}

bool GuiButtonHold(Rectangle rect, const char* text, Color bgColor)
{
    Vector2 touch = GetMousePosition();
    bool held = CheckCollisionPointRec(touch, rect) && IsMouseButtonDown(MOUSE_LEFT_BUTTON);
    DrawRectangleRec(rect, held ? Fade(WHITE, 0.5f) : Fade(bgColor, 0.75f));
    DrawRectangleLinesEx(rect, 2, WHITE);

    int fontSize = 16;
    int textW = MeasureText(text, fontSize);
    DrawText(text, rect.x + (rect.width - textW) / 2, rect.y + (rect.height - fontSize) / 2, fontSize, WHITE);
    return held;
}

void DrawSettingsMenu(void)
{
    DrawRectangle(0, 0, 960, 540, Fade(BLACK, 0.78f));
    DrawText("LIGA INDONESIA - SETTINGS GAME", 260, 35, 26, YELLOW);

    int leftX = 140, rightX = 520, w = 280, h = 48;

    const char* gfxNames[] = { "GRAFIK: RENDAH (FPS++)", "GRAFIK: SEDANG", "GRAFIK: TINGGI (HD)" };
    if (GuiButton({ (float)leftX, 110, (float)w, (float)h }, gfxNames[settings.graphic], DARKGREEN, WHITE))
        settings.graphic = (settings.graphic + 1) % 3;

    char fpsText[32];
    sprintf(fpsText, "TARGET FPS: %d FPS", settings.targetFps);
    if (GuiButton({ (float)leftX, 175, (float)w, (float)h }, fpsText, DARKBLUE, WHITE))
    {
        if (settings.targetFps == 60) settings.targetFps = 90;
        else if (settings.targetFps == 90) settings.targetFps = 120;
        else settings.targetFps = 60;
        SetTargetFPS(settings.targetFps);
    }

    char timeText[32];
    sprintf(timeText, "WAKTU: %d MENIT", settings.matchMinutes);
    if (GuiButton({ (float)leftX, 240, (float)w, (float)h }, timeText, PURPLE, WHITE))
    {
        if (settings.matchMinutes == 3) settings.matchMinutes = 6;
        else if (settings.matchMinutes == 6) settings.matchMinutes = 10;
        else settings.matchMinutes = 3;
    }

    if (GuiButton({ (float)rightX, 110, (float)w, (float)h }, settings.isNight ? "SUASANA: MALAM HARI" : "SUASANA: SIANG CERAH", MAROON, WHITE))
        settings.isNight = !settings.isNight;

    if (GuiButton({ (float)rightX, 175, (float)w, (float)h }, settings.dynamicCam ? "KAMERA: IKUTI BOLA" : "KAMERA: STATIS FULL", ORANGE, BLACK))
        settings.dynamicCam = !settings.dynamicCam;

    if (GuiButton({ 330, 360, 300, 65 }, "MULAI PERTANDINGAN >>", GREEN, BLACK))
    {
        matchTimer = 0.0f;
        playerPos = { 0.0f, 1.0f, 0.0f };
        ballPos   = { 2.0f, 0.45f, 0.0f };
        ballVel   = { 0.0f, 0.0f, 0.0f };
        currentState = STATE_PLAYING;
    }

    DrawText("Tips: HP Kentang tetap lancar di Grafik Tinggi karena CPU Optimizer aktif!", 195, 460, 16, LIGHTGRAY);
}

void DrawGameplayHUD(void)
{
    int gameSec = (int)(matchTimer * (90.0f / (settings.matchMinutes * 60.0f)) * 60.0f);
    int min = gameSec / 60;
    int sec = gameSec % 60;
    if (min >= 90) { min = 90; sec = 0; }

    DrawRectangle(15, 15, 360, 42, Fade(BLACK, 0.75f));
    char hudText[64];
    sprintf(hudText, "LIGA 1 | PERSEBAYA 0 - 0 PERSIB | %02d:%02d", min, sec);
    DrawText(hudText, 25, 27, 16, WHITE);

    DrawFPS(15, 65);
    DrawText(lastAction, 110, 65, 18, YELLOW);

    if (GuiButton({ 820, 15, 125, 40 }, "SETTINGS", DARKGRAY, WHITE))
        currentState = STATE_MENU;
}
