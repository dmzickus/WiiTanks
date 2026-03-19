#include "crossair.h"

Texture2D cross = LoadTexture("textures/crossair.png");

void drawCrossair(void) {
	DrawTexture(cross, GetMouseX() - 75, GetMouseY() - 75, BLUE);
}