#include "Map.h"
#include "Box.h"
#include <iostream>

using namespace std;

Map::Map() {
    width = 0;
    height = 0;
}

Map::Map(vector<Box> map) {
    this->map = map;
}

Map::Map(vector<vector<Box>> map) {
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

Map::Map(int width, int height, int boxSize) {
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
}

int Map::getWidth() {
    return width;
}

int Map::getHeight() {
    return height;
}

void Map::addBox(Box box) {
    map.push_back(box);
}

void Map::addBox(int x, int y, int size) {
    map.push_back(Box(x, y, size));
}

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
