#include "Map.h"
#include "Box.h"
#include "raylib.h"

using namespace std;

Map::Map() {
    width = 0;
    height = 0;
    url = "";
}

Map::Map(vector<vector<Box>> map, vector<Box> map1D, const char* backgroundURL) {

    if (map1D.size() == 0) {
        vector<Box> &classMap = this->map;
        classMap.resize(0);

        // making 2D vector into 1D vector
        int i, j;
        for (i = 0; i < map.size(); i++) {
            for (j = 0; j < map[i].size(); j++) {
                classMap.push_back(map[i][j]);
            }
        }
    }
    else {
        this->map = map1D;
    }

    this->url = backgroundURL;
    background = LoadTexture(url);
}

Map::Map(int width, int height, int boxSize, const char* backgroundURL) {
    width  = width / boxSize;
    height = height / boxSize;

    // sets exterior mapsize to given width
    map.resize(width * height);

    int i, j, elements;
    for (elements = 0; elements < map.size(); elements++) {
        i = elements / height;
        j = elements % height;


        map[elements] = Box(i * boxSize, j * boxSize, boxSize); // x, y, size
        map[elements].clearEntity(); // sets no player values in generated map

    }

    this->width  = width;
    this->height = height;

    this->url = backgroundURL;
    background = LoadTexture(url);
}

// GETTERS

int Map::getWidth() {
    return width;
}

int Map::getHeight() {
    return height;
}

Texture2D Map::getBackground() {
    return background;
}

const char* Map::getUrl() {
    return url;
}

// ADDING BOX FUNCTIONS

void Map::addBox(Box box) {
    map.push_back(box);
}

void Map::addBox(int x, int y, int size) {
    map.push_back(Box(x, y, size));
}

// GET GRID FUNCTIONS

vector<Box> &Map::getGrid() {
    return map;
}

vector<vector<Box>> Map::get2DGrid() {
    vector<vector<Box>> tmp(width);

    int i, j, elements;
    for (i = 0; i < tmp.size(); i++) {
        tmp[i].resize(height);
    }

    // cout << map.size() << endl;
    // cout << width << ", " << height << endl;

    for (elements = 0; elements < map.size(); elements++) {
        i = elements / height;
        j = elements % height;

        // cout << i << ',' << j << endl;   // to check coordinates

        tmp[i][j] = map[elements];

    }

    // cout << "\ndim: " << tmp.size() << ',' << tmp[0].size() << endl;
    // was used to check iterating correctly

    return tmp;
}

void Map::printMap() {
    for (int i = 0; i < map.size(); i++) {
        Box box = map[i];

        Texture2D image = box.getImage();
        Rectangle source = { 0, 0, (float)image.width, (float)image.height };

        // 1 = player
        switch (box.getEntity()) {
            case -1 :
            {
                break; // boundary
            }
            case 1 : // player
            case 2 : // bartender
            case 3 : // boss
            {
                DrawTexturePro(image, source, box.getRectangle(), {0.0}, 0.0f, WHITE);
                break;
            }

            //case -5 :
            //    DrawRectangleRec(box.getRectangle(), BLUE);
            //    break;

        }
        if (box.getEntity() == 1) {
            DrawTexturePro(image, source, box.getRectangle(), {0.0}, 0.0f, WHITE);
        }
        if (box.getEntity() == -1) {    // in a boundary
            // DrawRectangleRec(box.getRectangle(), RED);
        }

   }
}

void Map::printBackdrop(float width, float height, float x, float y) {
    Rectangle source = { x, y, (float)background.width, (float)background.height };
    Rectangle dest   = { 0, 0, width, height};
    DrawTexturePro(background, source, dest, {0, 0}, 0.0f, WHITE);
}


Box &Map::boxAt(int x, int y) {
    return map[x * height + y];
}

void Map::startAt(int x, int y) {
    playerStart.push_back(x);
    playerStart.push_back(y);
}

vector<int> Map::getStart() {
    return playerStart;
}
