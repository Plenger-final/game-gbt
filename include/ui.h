#ifndef UI_H
#define UI_H

#include "raylib.h"

bool GuiButton(Rectangle rect, const char* text, Color bgColor, Color textColor);
bool GuiButtonHold(Rectangle rect, const char* text, Color bgColor);
void DrawSettingsMenu(void);
void DrawGameplayHUD(void);

#endif
