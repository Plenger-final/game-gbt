#include "../include/stadium.h"
#include "../include/config.h"
#include <math.h>

static void Line(float x1, float z1, float x2, float z2)
{
    Vector3 c = { (x1 + x2) / 2.0f, LINE_H / 2.0f, (z1 + z2) / 2.0f };
    DrawCube(c, fabsf(x2 - x1) + LINE_T, LINE_H, fabsf(z2 - z1) + LINE_T, WHITE);
}

static void Bar(Vector3 a, Vector3 b)
{
    Vector3 c = { (a.x + b.x) / 2.0f, (a.y + b.y) / 2.0f, (a.z + b.z) / 2.0f };
    DrawCube(c, fabsf(b.x - a.x) + 0.22f, fabsf(b.y - a.y) + 0.22f, fabsf(b.z - a.z) + 0.22f, WHITE);
}

static void DrawGoal(float s)
{
    float x0 = s * HALF_L, x1 = s * (HALF_L + 2.2f);
    float w = 3.66f, h = 2.44f;
    Bar({ x0, 0, -w }, { x0, h, -w });
    Bar({ x0, 0,  w }, { x0, h,  w });
    Bar({ x0, h, -w }, { x0, h,  w });
    Bar({ x1, 0, -w }, { x1, h, -w });
    Bar({ x1, 0,  w }, { x1, h,  w });
    Bar({ x1, h, -w }, { x1, h,  w });
    Bar({ x0, h, -w }, { x1, h, -w });
    Bar({ x0, h,  w }, { x1, h,  w });
}

static void DrawGBTStand(float cx, float cz, float length, float dirX, float dirZ, bool hasRoof)
{
    Color gbtGreen  = { 34, 155, 65, 255 };
    Color gbtYellow = { 245, 200, 25, 255 };
    Color wallGray  = { 190, 195, 200, 255 };
    Color roofRed   = { 180, 40, 40, 255 };

    int tiers = (settings.graphic == GFX_LOW) ? 3 : 5;
    float stepDepth = (settings.graphic == GFX_LOW) ? 4.0f : 2.4f;
    float stepHeight = (settings.graphic == GFX_LOW) ? 2.6f : 1.6f;

    for (int i = 0; i < tiers; i++)
    {
        float offset = i * stepDepth;
        float h = (i + 1) * stepHeight;
        float posX = cx + dirX * offset;
        float posZ = cz + dirZ * offset;
        Color seatColor = (i % 2 == 0) ? gbtGreen : gbtYellow;

        if (dirZ != 0)
        {
            DrawCube({ posX, h / 2.0f, posZ }, length, h, stepDepth, seatColor);
            if (settings.graphic == GFX_HIGH)
                DrawCubeWires({ posX, h / 2.0f, posZ }, length, h, stepDepth, DARKGREEN);
        }
        else
        {
            DrawCube({ posX, h / 2.0f, posZ }, stepDepth, h, length, seatColor);
            if (settings.graphic == GFX_HIGH)
                DrawCubeWires({ posX, h / 2.0f, posZ }, stepDepth, h, length, DARKGREEN);
        }
    }

    float outerOffset = tiers * stepDepth + 0.5f;
    float totalH = tiers * stepHeight + 1.5f;
    if (dirZ != 0)
        DrawCube({ cx, totalH / 2.0f, cz + dirZ * outerOffset }, length + 2.0f, totalH, 1.2f, wallGray);
    else
        DrawCube({ cx + dirX * outerOffset, totalH / 2.0f, cz }, 1.2f, totalH, length + 2.0f, wallGray);

    if (hasRoof && dirZ != 0)
    {
        float roofY = totalH + 2.0f;
        DrawCube({ cx, roofY + 0.8f, cz + dirZ * (stepDepth * 3.5f) }, length + 2.0f, 0.5f, 8.0f, LIGHTGRAY);
        DrawCube({ cx, roofY, cz + dirZ * (stepDepth * 0.5f) }, length + 2.0f, 0.6f, 6.0f, roofRed);
        if (settings.graphic >= GFX_MED)
        {
            for (float x = -length / 2.0f + 5.0f; x <= length / 2.0f - 5.0f; x += 18.0f)
                DrawCube({ cx + x, totalH / 2.0f + 1.0f, cz + dirZ * outerOffset }, 0.6f, totalH + 2.5f, 0.6f, DARKGRAY);
        }
    }
}

void DrawStadium3D(void)
{
    Color skyCol = settings.isNight ? (Color){ 15, 22, 38, 255 } : (Color){ 135, 195, 235, 255 };
    ClearBackground(skyCol);

    BeginMode3D(camera);

    // Lintasan Atletik Merah Bata
    DrawCube({ 0, -0.6f, 0 }, 136.0f, 1.0f, 98.0f, { 185, 70, 55, 255 });
    if (settings.graphic >= GFX_MED)
    {
        DrawCubeWires({ 0, -0.08f, 0 }, 130.0f, 0.02f, 92.0f, WHITE);
        DrawCubeWires({ 0, -0.08f, 0 }, 125.0f, 0.02f, 87.0f, WHITE);
    }

    // Rumput Lapangan
    Color grassDark  = { 34, 139, 34, 255 };
    Color grassLight = { 46, 160, 46, 255 };
    DrawCube({ 0, -0.5f, 0 }, 118.0f, 1.0f, 81.0f, grassDark);

    if (settings.graphic >= GFX_MED)
    {
        float stripW = (HALF_L * 2.0f) / 10.0f;
        for (int i = 0; i < 10; i += 2)
        {
            float sx = -HALF_L + (i + 0.5f) * stripW;
            DrawCube({ sx, -0.49f, 0 }, stripW, 1.0f, HALF_W * 2.0f, grassLight);
        }
    }

    // Garis Lapangan
    Line(-HALF_L, -HALF_W,  HALF_L, -HALF_W);
    Line(-HALF_L,  HALF_W,  HALF_L,  HALF_W);
    Line(-HALF_L, -HALF_W, -HALF_L,  HALF_W);
    Line( HALF_L, -HALF_W,  HALF_L,  HALF_W);
    Line(0, -HALF_W, 0, HALF_W);

    int segments = (settings.graphic == GFX_LOW) ? 36 : (settings.graphic == GFX_MED ? 72 : 120);
    for (int i = 0; i < segments; i++)
    {
        float a = i * 2.0f * PI / (float)segments;
        DrawCube({ 9.15f * cosf(a), LINE_H / 2.0f, 9.15f * sinf(a) }, 0.45f, LINE_H, 0.45f, WHITE);
    }
    DrawCube({ 0, LINE_H / 2.0f, 0 }, 0.8f, LINE_H, 0.8f, WHITE);

    for (int k = 0; k < 2; k++)
    {
        float s = (k == 0) ? -1.0f : 1.0f;
        float xg = s * HALF_L;
        float xp = s * (HALF_L - 16.5f);
        Line(xp, -20.15f, xp, 20.15f);
        Line(xg, -20.15f, xp, -20.15f);
        Line(xg,  20.15f, xp,  20.15f);

        float xk = s * (HALF_L - 5.5f);
        Line(xk, -9.16f, xk, 9.16f);
        Line(xg, -9.16f, xk, -9.16f);
        Line(xg,  9.16f, xk,  9.16f);
        DrawCube({ s * (HALF_L - 11.0f), LINE_H / 2.0f, 0 }, 0.6f, LINE_H, 0.6f, WHITE);
    }

    // Gawang & Tribun GBT
    DrawGoal(-1.0f);
    DrawGoal( 1.0f);
    DrawGBTStand(0.0f, -49.5f, 136.0f,  0.0f, -1.0f, true);
    DrawGBTStand(0.0f,  49.5f, 136.0f,  0.0f,  1.0f, false);
    DrawGBTStand(-68.5f, 0.0f,  98.0f, -1.0f,  0.0f, false);
    DrawGBTStand( 68.5f, 0.0f,  98.0f,  1.0f,  0.0f, false);

    // Papan Skor LED
    DrawCube({ 81.0f, 12.5f, 0.0f }, 1.0f, 4.5f, 14.0f, BLACK);
    if (settings.graphic >= GFX_MED)
        DrawCubeWires({ 81.0f, 12.5f, 0.0f }, 1.2f, 4.7f, 14.2f, YELLOW);

    // Pemain, Bola, & Bayangan (Aktif di Semua Grafik)
    DrawCube({ playerPos.x, 0.05f, playerPos.z }, 1.3f, 0.02f, 1.3f, Fade(BLACK, 0.4f));
    DrawCube({ ballPos.x, 0.05f, ballPos.z }, 0.9f, 0.02f, 0.9f, Fade(BLACK, 0.4f));

    DrawCube(playerPos, 1.1f, 2.0f, 1.1f, LIME);
    DrawCube({ playerPos.x, playerPos.y + 1.3f, playerPos.z }, 0.8f, 0.8f, 0.8f, BEIGE);
    DrawSphere(ballPos, 0.45f, WHITE);

    EndMode3D();
}
