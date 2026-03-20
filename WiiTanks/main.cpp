#include <raylib.h>
#include <iostream>

#include "playerTank.h"
#include "map.h"
#include "projectile_handler.h"
#include "crossair.h"

ProjectileHandler* proj_hand;
PlayerTank* player;

void gameLogic();
void gameInit();
int main() {
    
    //Initialize game and load tank images
    gameInit();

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

    player = new PlayerTank(PURPLE);
    proj_hand = new ProjectileHandler(player);

    loadCross();
    HideCursor();
}

void particles(float delta) {
    proj_hand->createProjectiles();
    proj_hand->updateProjectiles(delta);
    proj_hand->drawProjectiles();
}

void gameLogic() {

    float delta = GetFrameTime();
    //draw map
    drawMap();
    particles(delta);
    player->move(delta);
    drawCrossair();
}
