#pragma once

#include "raylib.h"
#include <string>

using namespace std;

class Item {
    public:
        Item();

        Item(string name, Texture2D sprite, int attribute, bool isWeapon) {
            this->name = name;
            this->sprite = sprite;
            this->attribute = attribute;
            this->isWeapon = isWeapon;
        }

        string GetName() {
            return name;
        }

        Texture2D GetSprite() {
            return sprite;
        }

        int GetAttribute(){
            return attribute;
        }

        bool getType() {
            return isWeapon;
        }

    private:
        string name;
        Texture2D sprite;
        int attribute;
        bool isWeapon;
};
