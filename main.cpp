#include <cctype>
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

vector<string> readUrl(string url, string slash, string filetype) {
    ifstream inputFile;

    inputFile.open( (url + ".txt").c_str() );

    vector<string> urlObjects;
    string tmpUrl;

    while(!inputFile.fail()) {
        inputFile >> tmpUrl;
        urlObjects.push_back(url + slash + tmpUrl + "." + filetype);
    }

    inputFile.close();
    urlObjects.pop_back();

    return urlObjects;
}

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

    string slash;
    cout << "Are you a window or linux user? " << endl;
    cin >> slash;

    if (tolower(slash[0]) == 'w') {
        slash = "\\";
    }
    else {
        slash = "/";
    }

    vector<string> Assets = readUrl("Assets", slash, "png");
    vector<string> Audio  = readUrl("Audio" , slash, "png");

    /* raylib graphics + games library: open a window, size 1000x800 pixels */
    InitWindow(1200, 800, "Final Project");

    Texture2D tmp = LoadTexture(Assets[0].c_str());

    if (tmp.id == 0) {
        CloseWindow();
        return -1;
    }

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

    Map map(GetScreenWidth(), GetScreenHeight(), boxSize);

    vector<vector<Box>> grid = map.get2DGrid();

    int i, j;
    int player_x = 0, player_y = 0;
    Box* playerBox = &grid[player_x][player_y];

    playerBox->setEntity();

    vector<int> move;
    while (!WindowShouldClose()) {

        BeginDrawing();

        ClearBackground(WHITE);

        // player movement

        move = movePlayer(GetKeyPressed(), player_x, player_y, width, height);

        playerBox->clearEntity();

        player_x += move[0];
        player_y += move[1];

        playerBox = &grid[player_x][player_y];

        playerBox->setEntity();

        // grid display
        for (i = 0; i < grid.size(); i++) {
            for (j = 0; j < grid[i].size(); j++) {
                Box curr = grid[i][j];

                x = curr.getRectangle().x;
                y = curr.getRectangle().y;

                /*if ((i+j) % 2 == 0) {
                    DrawRectangleRec(curr.getRectangle(), WHITE);
                }
                else {
                    DrawRectangleRec(curr.getRectangle(), GRAY);
                }*/
                if (curr.hasEntity()) {
                    DrawCircle(x + boxSize/2, y + boxSize/2, boxSize/2.f, BLACK);
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    UnloadTexture(tmp);

    delete playerBox;

    return 0;
}
