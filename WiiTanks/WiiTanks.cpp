#include <raylib.h>
#include <iostream>

#include "player.h"
#include "map.h"
#include "projectiles.cpp"
#include "projectiles_ll.cpp"

ProjectileHandler* proj_hand;

void gameLogic();
void gameInit();
int main() {

    //Initialize game and load tank images
    gameInit();
    load_images();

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

    proj_hand = new ProjectileHandler();
}

void particles(float delta) {
    proj_hand->createParticles();
    proj_hand->updateParticles(delta);
    proj_hand->drawParticles();
}

void gameLogic() {
    float delta = GetFrameTime();
    //draw map
    drawMap();
    playerMove(delta);      // moves and draws the player
    particles(delta);
}
