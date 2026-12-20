#pragma once
#include <vector>
#include "Box.h"

using namespace std;

class Map {
    public:
        Map();
        Map(vector<Box> map); // prebuilt map
        Map(vector<vector<Box>> map); // legacy support (first iteration)
        Map(int width, int height, int boxSize); // builds by w*h/boxSize

        vector<Box> &getGrid();
        vector<vector<Box>> get2DGrid(); // legacy support

        int getWidth();
        int getHeight();

        void addBox(Box box);
        void addBox(int x, int y, int size);

    private:
        int width;
        int height;
        vector<Box> map;
};
