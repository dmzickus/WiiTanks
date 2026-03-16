#include "raylib.h"

int main() {
    // Determin the Game Window Width and Height
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();

    // Initialize the Window
    InitWindow(screenWidth, screenHeight, "Wii Tanks");

    // Setting the Frames Per Second
    SetTargetFPS(GetMonitorRefreshRate(0));

    const float playerSpeed = 1;

    const int tankWidth = 50;
    const int tankHeight = 50;
    float tankX = 500;
    float tankY = 500;

    // The Game Loop
    while (!WindowShouldClose() /*WindowShouldClose returns true if esc is clicked and closes the window*/) {
        int delta = GetFrameTime();
        delta = 1;

        // Setup Canvas
        BeginDrawing();
        // Clear canvas to a specific color to avoid flicker
        ClearBackground(BLACK);

        // Here goes all the Game Logic
        if (IsKeyDown(KEY_A)) {
            tankX -= playerSpeed * delta;
        } 
        if (IsKeyDown(KEY_D)) {
            tankX += playerSpeed * delta;
        }
        if (IsKeyDown(KEY_W)) {
            tankY -= playerSpeed * delta;
        }
        if (IsKeyDown(KEY_S)) {
            tankY += playerSpeed * delta;
        }
        DrawRectangle(tankX, tankY, tankWidth, tankHeight, WHITE);

        // teardown Canvas
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
