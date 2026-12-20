#pragma once
#include "raylib.h"

class Box {
    public:
        Box();
        Box(int x, int y, int size);

        Rectangle getRectangle();

        int getEntity();

        void setEntity(int entity = 1);
        void clearEntity();

    private:
        Rectangle box; // has x, y, width, height componenet in struct (public)
        int entity;
};
