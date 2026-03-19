#include <raylib.h>

#include "playerTank.h"
#include "map.h"
#include "projectiles.h"
#include <iostream>
#include "playerTank.cpp"

void gameLogic();
void gameInit();
int main() {
    
    //Initialize game and load tank images
    gameInit();
    loadCross();
    HideCursor();

    PlayerTank player = PlayerTank(PURPLE);

    // The Game Loop
    while (!WindowShouldClose() /*WindowShouldClose returns true if esc is clicked and closes the window*/) {
        // Setup Canvas
        BeginDrawing();
        // Clear canvas to a specific color to avoid flicker
        ClearBackground(BLACK); 

        // Here goes all the Game Logic
        float delta = GetFrameTime();
        //draw map
        drawMap();
        createProjectiles();
        moveProjectiles(delta); // moves and draws existing projectiles
        player.move(delta);
        drawCrossair();
        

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
