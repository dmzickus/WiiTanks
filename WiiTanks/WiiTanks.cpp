#include <raylib.h>

#include "player.h"
#include "map.h"
#include "projectiles.h"
#include <iostream>

void gameLogic();
void gameInit();
int main() {

    //Initialize game and load tank images
    gameInit();
    load_images();
    HideCursor();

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

void gameInit() {
    // Determin the Game Window Width and Height
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();

    // initialize map
    initMap();

    // Initialize the Window
    InitWindow(screenWidth, screenHeight, "Wii Tanks");

    // Setting the Frames Per Second
    SetTargetFPS(GetMonitorRefreshRate(0));
}

void gameLogic() {
    float delta = GetFrameTime();
    //draw map
    drawMap();
    playerMove(delta);      // moves and draws the player
    createProjectiles();
    moveProjectiles(delta); // moves and draws existing projectiles
    drawCrossair();
}
