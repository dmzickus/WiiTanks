#include <raylib.h>
#include "player.h"
#include "map.h"

void gameLogic();
int main() {
    // Determin the Game Window Width and Height
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();

    // Initialize the Window
    InitWindow(screenWidth, screenHeight, "Wii Tanks");

    // Setting the Frames Per Second
    SetTargetFPS(GetMonitorRefreshRate(0));

    // initialize map
    initMap();

    // The Game Loop
    while (!WindowShouldClose() /*WindowShouldClose returns true if esc is clicked and closes the window*/) {
        // Setup Canvas
        BeginDrawing();
        // Clear canvas to a specific color to avoid flicker
        ClearBackground(BLACK);

        // Here goes all the Game Logic
        gameLogic();

        // teardown Canvas
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

void gameLogic() {
    float delta = GetFrameTime();

    // move based on key inputs
    if (IsKeyDown(KEY_A)) {
        movePlayerLeft(delta);
    }
    if (IsKeyDown(KEY_D)) {
        movePlayerRight(delta);
    }
    if (IsKeyDown(KEY_W)) {
        movePlayerUp(delta);
    }
    if (IsKeyDown(KEY_S)) {
        movePlayerDown(delta);
    }
    
    //draw map and player
    drawMap();
    drawPlayer();


}
