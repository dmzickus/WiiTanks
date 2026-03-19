#include "crossair.h"

Texture2D cross;

void loadCross(void) {
	cross = LoadTexture("textures/crossair.PNG");

}

void drawCrossair(void) {
	DrawTexture(cross, GetMouseX() - 75, GetMouseY() - 75, BLUE);
}