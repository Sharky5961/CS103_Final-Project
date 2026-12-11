#pragma once
#include <iostream>
#include <vector>
#include "Box.h"

using namespace std;

class Map {
    public:
        Map();
        Map(int width, int height, int boxSize);

        vector<vector<Box>> &getGrid();

        int getWidth();
        int getHeight();

    private:
        int width;
        int height;
        vector<vector<Box>> map;
};
