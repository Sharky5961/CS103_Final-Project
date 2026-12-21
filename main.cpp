#include <iostream>
#include <fstream>
#include <vector>

#include "raylib.h"
#include "Object.h"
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

void movePlayer(Box* &playerBox, int &player_x, int &player_y, Map* &map);

void runSong(Music song) {
    if (IsMusicValid(song) && !IsMusicStreamPlaying(song)) {
        PlayMusicStream(song);
        SetMusicVolume(song, 1);
    }
    else {
        UpdateMusicStream(song);
    }
}

const vector<string> Assets = readUrl("Assets", "png");
const vector<string> Audio  = readUrl("Audio" , "mp3");

// BUILD MAP and SET MAP

const int boxSize = 100; // might need to resize window b/c box cut off for some values

vector<Map> maps;

int main() {

    /* raylib graphics + games library: open a window, size 1000x800 pixels */
    InitWindow(1200, 800, "Final Project");
    InitAudioDevice();

    if (!IsAudioDeviceReady()) {
        cout << "Critical Error! Audio Device is not ready!!!!!!!!!!!!" << endl;
        CloseAudioDevice();
        CloseWindow();
    }
    else {
        SetMasterVolume(0.5);
    }

    // FPS = frame rate, 30 per second, caps the window rendering
    SetTargetFPS(30);

    int width = GetScreenWidth(), height = GetScreenHeight();

// GLOBAL MAP VECTOR
    maps =
{
    Map(GetScreenWidth(), GetScreenHeight(), boxSize, Assets[0].c_str()),
    Map(GetScreenWidth(), GetScreenHeight(), boxSize, Assets[1].c_str()),
    Map(GetScreenWidth(), GetScreenHeight(), boxSize, Assets[2].c_str()),
    Map(GetScreenWidth(), GetScreenHeight(), boxSize, Assets[3].c_str()),

};

// -------------------- SETTING UP MAP_1 --------------------

    maps[0].startAt(0, 4);

    int i, j;
    for (i = 0; i < maps[0].getWidth() ; i++) {
        maps[0].boxAt(i, 3).setEntity(-1); // check movement function (bottom) to learn entity numbers
        maps[2].boxAt(i, 3).setEntity(-1);
    }
    maps[0].boxAt(7,3).setEntity(-2);

// -------------------- SETTING UP MAP_2 --------------------

    maps[1].startAt(3, 5);

    for (i = 0; i < maps[1].getWidth(); i++) {
        for (j = 0; j < maps[1].getHeight() - 3 ; j++) {
            Box& box = maps[1].boxAt(i, j);

            box.clearEntity();
            box.setEntity(-1); // check movement function (bottom) to learn entity numbers
        }
    }

    // hard code
    i = 6, j = 5;
    maps[1].boxAt(i, j).setEntity(2);
    maps[1].boxAt(i, j).setImage(Assets[8].c_str());
    maps[1].boxAt(2, 5).setEntity(-4);

    maps[3].boxAt(6, 1).setEntity(3);
    maps[3].boxAt(6, 1).setImage(Assets[9].c_str());


// -------------------- SETTING UP MAP_3 --------------------

    maps[2].startAt(1, 5);
    for (i = 0; i < maps[2].getHeight() ; i++) {
        maps[0].boxAt(maps[0].getWidth() - 1, i).setEntity(-3); // check movement function (bottom) to learn entity numbers
        maps[2].boxAt(0, i).setEntity(-4); // returns to map 1
    }

    maps[2].boxAt(5,4).setEntity(-5);

// -------------------- SETTING UP MAP_4 --------------------

    maps[3].startAt(3, maps[3].getHeight()-2);

    for (i = 0; i < maps[3].getWidth() ; i++) {
        maps[3].boxAt(i, maps[3].getHeight()-1).setEntity(-3);
    }

// IMPORTANT FOR START UP

    Map* map = &maps[0];

    int player_x = map->getStart()[0], player_y = map->getStart()[1];
    Box* playerBox = &map->boxAt(player_x, player_y);

    playerBox->setEntity();

// ------------------------------------------- PROGRAM START -------------------------------------------

    Object startScreen("Assets/setting.png", width/2.f, height/3.f, width/3, height/4);

    bool start = false;
    string message = "Enter to start!";

    vector<Music> songs(Audio.size());
    map = nullptr;

    for (i = 0; i < songs.size(); i++) {
        songs[i] = LoadMusicStream(Audio[i].c_str());
    }

    while (!WindowShouldClose()) {

        BeginDrawing();

        ClearBackground(LIGHTGRAY);

        if (!start) {

            runSong(songs[0]);

            startScreen.updateImage();

            DrawText(message.c_str(), width/2 - message.size() * 13, height/1.5, 50, BLACK);

            if (IsKeyReleased(KEY_ENTER)) {
                start = true;
            }

            map = &maps[0];
        }

        else {

  // ------------- Song Map List -------------
            if (map == &maps[0]) {
                runSong(songs[3]);
            }
            else if (map == &maps[1]) {
                runSong(songs[2]);
            }
            else if (map == &maps[2]) {
                runSong(songs[1]);
            }
            else if (map == &maps[3]) {
                runSong(songs[1]);
            }

    // -------------  Map Generation -------------
            map->printBackdrop(width, height);
            map->printMap();

            // player movement
            movePlayer(playerBox, player_x, player_y, map);
        }


        EndDrawing();
    }

// PROGRAM END

    CloseWindow();

    delete playerBox;

    for (i = 0; i < songs.size(); i++) {
        UnloadMusicStream(songs[i]);
    }

    return 0;
}

/*  [ Claude ] suggestion of Box*& playerBox
 *
 *  Before, there was a trail as player maneuvers around the map,
 *  fix takes out this issue and same for Map*& map
 *
 */

void movePlayer(Box* &playerBox, int &player_x, int &player_y, Map* &map) {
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
        if (player_y + 1 < map->getHeight()) {
            y = 1; // moves "down" the array
        }
    }
    if (IsKeyReleased(KEY_RIGHT) || IsKeyReleased(KEY_D)) {
        if (player_x + 1 < map->getWidth()) {
            x = 1; // moves "right" the array
        }
    }

    if (playerBox->getEntity() == -1) {
        playerBox->setEntity(-1);
    }
    else {
        playerBox->clearEntity();
    }

    playerBox->clearImage();

    int nextBoxEntity = map->boxAt(player_x + x, player_y + y).getEntity();

    switch (nextBoxEntity) {
        case 0 :
        {
            player_x += x;
            player_y += y;

            playerBox = &map->boxAt(player_x, player_y);

            break;
        }
        case -1 : {
            break; // is a boundary
        }
        case -2 : // to map 1
        {
            map = &maps[1];
            player_x = map->getStart()[0];
            player_y = map->getStart()[1];

            break;
        }
        case -3 : // to map 2
        {

            if (map == &maps[0]) {
                map = &maps[2];

                player_x = 1;
                player_y += y;
            }

            else if (map == &maps[3]) {
                map = &maps[2];
                player_x = 5;
                player_y = 5;
            }

            break;
        }
        case -4 : // to map 0
        {
            if (map == &maps[1]) {
                map = &maps[0];

                player_x = 7;
                player_y = 4;
            }
            else if (map == &maps[2]) {
                map = &maps[0];

                player_x = map->getWidth()-2; // 1 less b/c boundary
                player_y += y;
            }



            break;
        }
        case -5 : // to map 3
        {
            map = &maps[3];
            player_x = map->getStart()[0];
            player_y = map->getStart()[1];

            break;
        }
    }

    playerBox = &map->boxAt(player_x, player_y); // map traveling bug solved by Claude

    playerBox->setEntity();
    playerBox->setImage(Assets[4].c_str());

}
