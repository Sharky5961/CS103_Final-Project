#include <iostream>
#include <fstream>
#include <vector>

#include "raylib.h"
#include "Map.h"
#include "Box.h"

using namespace std;

/* Debugging w/ Claude
 *  The query is pretty long, but main point was when loading up files
 *  the image id wouldn't be obtained.
 *
 *  Suggestion was just to do c_str() at call site
 */

vector<string> readUrl(string url, string filetype) {
    ifstream inputFile;

    inputFile.open( (url + ".txt").c_str() );

    vector<string> urlObjects;
    string tmpUrl;

    while(!inputFile.fail()) {
        inputFile >> tmpUrl;
        urlObjects.push_back(url + "/" + tmpUrl + "." + filetype);
    }

    inputFile.close();
    urlObjects.pop_back();

    return urlObjects;
}

int entityAt(Box* &playerBox, int &player_x, int &player_y, Map &map);

void movePlayer(Box* &playerBox, int &player_x, int &player_y, Map &map);

int main() {

    vector<string> Assets = readUrl("Assets", "png");
    vector<string> Audio  = readUrl("Audio" , "png");

    /* raylib graphics + games library: open a window, size 1000x800 pixels */
    InitWindow(1200, 800, "Final Project");

    // FPS = frame rate, 30 per second, caps the window rendering
    SetTargetFPS(30);

// BUILD MAP

    const int boxSize = 100; // might need to resize window b/c box cut off for some values

    Map map(GetScreenWidth(), GetScreenHeight(), boxSize);

// PLAYER

    int player_x = 0, player_y = 0;
    Box* playerBox = &map.boxAt(player_x, player_y);

    playerBox->setEntity();

    map.boxAt(5, 5).setEntity(-1);

// PROGRAM START

    while (!WindowShouldClose()) {

        BeginDrawing();

        ClearBackground(WHITE);

        // player movement
        movePlayer(playerBox, player_x, player_y, map);

        map.printMap();

        EndDrawing();
    }

// PROGRAM END

    CloseWindow();

    delete playerBox;

    return 0;
}

/*  [ Claude ] suggestion of Box*& playerBox
 *
 *  Before, there was a trail as player maneuvers around the map,
 *  fix takes out this issue
 *
 */

void movePlayer(Box* &playerBox, int &player_x, int &player_y, Map &map) {
    int x = 0, y = 0;

    if (IsKeyReleased(KEY_UP) || IsKeyReleased(KEY_W)) {
        if (player_y - 1 >= 0) {
            y = -1;
        }
    }
    if (IsKeyReleased(KEY_LEFT) || IsKeyReleased(KEY_A)) {
        if (player_x - 1 >= 0) {
            x = -1;
        }
    }
    if (IsKeyReleased(KEY_DOWN) || IsKeyReleased(KEY_S)) {
        if (player_y + 1 < map.getHeight()) {
            y = 1; // moves "down" the array
        }
    }
    if (IsKeyReleased(KEY_RIGHT) || IsKeyReleased(KEY_D)) {
        if (player_x + 1 < map.getWidth()) {
            x = 1; // moves "right" the array
        }
    }

    playerBox->clearEntity();

    int nextBoxEntity = map.boxAt(player_x + x, player_y + y).getEntity();

    if (nextBoxEntity == 0) {
        player_x += x;
        player_y += y;

        playerBox = &map.boxAt(player_x, player_y);
    }

    playerBox->setEntity();


}
