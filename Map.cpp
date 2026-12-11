#include "Map.h"

using namespace std;

Map::Map() {
    width = 0;
    height = 0;
}

Map::Map(int width, int height, int boxSize) {
    map.resize(width);

    int i, j;
    for (i = 0; i < map.size(); i++) {
        map[i].resize(height);
        for (j = 0; j < map[i].size(); j++) {
            map[i][j] = Box(i * boxSize, j * boxSize, boxSize);
            map[i][j].clearEntity();
        }
    }
}

int Map::getWidth() {
    return width;
}

int Map::getHeight() {
    return height;
}

vector<vector<Box>>& Map::getGrid() {
    return map;
}
