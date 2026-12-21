#pragma once
#include <vector>
#include "Box.h"
#include "raylib.h"


using namespace std;

class Map {
    public:
        Map();

        //Map(); // prebuilt map
        Map(vector<vector<Box>> map = {{}}, vector<Box> map1D = {}, const char* backgroundURL = ""); // legacy support (first iteration)

        Map(int width = 0, int height = 0, int boxSize = 0, const char* backgroundURL = ""); // builds by w*h/boxSize

        vector<Box> &getGrid();
        vector<vector<Box>> get2DGrid(); // legacy support

        int getWidth();
        int getHeight();

        const char* getUrl();
        Texture2D getBackground();

        void addBox(Box box);
        void addBox(int x, int y, int size);

        void printMap();
        void printBackdrop(float width, float height, float x = 0, float y = 0);

        Box &boxAt(int x, int y);
        void startAt(int x, int y);

        vector<int> getStart();

    private:
        vector<int> playerStart;

        const char* url;
        Texture2D background;

        int width;
        int height;

        vector<Box> map;
};
