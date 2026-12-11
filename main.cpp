#include <iostream>
#include <vector>
#include "raylib.h"
#include "Map.h"
#include "Box.h"

using namespace std;

vector<int> movePlayer(int key, int x, int y, int width, int height) {
    vector <int> pos = {0, 0};

    if (IsKeyReleased(KEY_UP) || IsKeyReleased(KEY_W)) {
        if (y - 1 >= 0) {
            pos[1] = -1;
        }
    }
    if (IsKeyReleased(KEY_LEFT) || IsKeyReleased(KEY_A)) {
        if (x - 1 >= 0) {
            pos[0] = -1;
        }
    }
    if (IsKeyReleased(KEY_DOWN) || IsKeyReleased(KEY_S)) {
        if (y + 1 < height) {
            pos[1] = 1; // moves "down" the array
        }
    }
    if (IsKeyReleased(KEY_RIGHT) || IsKeyReleased(KEY_D)) {
        if (x + 1 < width) {
            pos[0] = 1; // moves "right" the array
        }
    }

    return pos;
}

int main() {

    /* raylib graphics + games library: open a window, size 1000x800 pixels */
    InitWindow(1200, 800, "hackathon example");

    // FPS = frame rate, 30 per second, caps the window rendering
    SetTargetFPS(30);

    // load a TEXTURE, an image that will fill a shape
    /* more info: https://www.raylib.com/examples/textures/loader.html?name=textures_image_drawing */

    /* opens the graphics library window! */

    int x, y;
    const int boxSize = 100; // might need to resize window b/c box cut off for some values

    int width, height;

    width = GetScreenWidth()/boxSize;
    height = GetScreenHeight()/boxSize;

    Map map(width, height, boxSize);
    vector<vector<Box>> grid = map.getGrid();

    int i, j;
    for (i = 0; i < grid.size(); i++) {
        grid[i].resize(height);
        for (j = 0; j < grid[i].size(); j++) {
            grid[i][j] = Box(i * boxSize, j * boxSize, boxSize);
            grid[i][j].clearEntity();
        }
    }

    int player_x = 0, player_y = 0;
    Box* playerBox = &grid[player_x][player_y];

    playerBox->setEntity();

    vector<int> move;
    while (!WindowShouldClose()) {

        BeginDrawing();

        ClearBackground(BLACK);

        // player movement

        move = movePlayer(GetKeyPressed(), player_x, player_y, width, height);

        playerBox->clearEntity();

        player_x += move[0];
        player_y += move[1];

        playerBox = &grid[player_x][player_y];

        playerBox->setEntity();

    /*
        if (IsKeyReleased(KEY_UP) || IsKeyReleased(KEY_W)) {
            if (player_y - 1 >= 0) {
                playerBox->clearEntity();
                player_y--; // moves "up" the array

                playerBox = &grid[player_x][player_y];
                playerBox->setEntity();
            }
        }
        if (IsKeyReleased(KEY_LEFT) || IsKeyReleased(KEY_A)) {
            if (player_x - 1 >= 0) {
                playerBox->clearEntity();
                player_x--; // moves "left" the array

                playerBox = &grid[player_x][player_y];
                playerBox->setEntity();
            }
        }
        if (IsKeyReleased(KEY_DOWN) || IsKeyReleased(KEY_S)) {
            if (player_y + 1 < grid[player_x].size()) {
                playerBox->clearEntity();
                player_y++; // moves "down" the array

                playerBox = &grid[player_x][player_y];
                playerBox->setEntity();
            }
        }
        if (IsKeyReleased(KEY_RIGHT) || IsKeyReleased(KEY_D)) {
            if (player_x + 1 < grid.size()) {
                playerBox->clearEntity();
                player_x++; // moves "right" the array

                playerBox = &grid[player_x][player_y];
                playerBox->setEntity();
            }
        }
    */
        // grid display)
        for (i = 0; i < grid.size(); i++) {
            for (j = 0; j < grid[i].size(); j++) {
                Box curr = grid[i][j];

                x = curr.getRectangle().x;
                y = curr.getRectangle().y;

                if ((i+j) % 2 == 0) {
                    DrawRectangleRec(curr.getRectangle(), WHITE);
                }
                else {
                    DrawRectangleRec(curr.getRectangle(), GRAY);
                }
                if (curr.hasEntity()) {
                    DrawCircle(x + boxSize/2, y + boxSize/2, boxSize/2.f, BLACK);
                }
            }
        }

        /*
        for (x = 0; x < width; x += boxSize) {
            for (y = 0; y < height; y += boxSize) {
                if ((x+y) % (2*boxSize) == 0) {
                    DrawRectangle(x, y, boxSize, boxSize, WHITE);
                }
                else {
                    DrawRectangle(x, y, boxSize, boxSize, GRAY);
                }
            }
        }
        */
        EndDrawing();
    }

    CloseWindow();
    delete playerBox;

    return 0;
}
