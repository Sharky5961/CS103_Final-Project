#pragma once

#include "Item.h"
#include "raylib.h"
#include <vector>

using namespace std;

class Inventory {
    public:
        void ToggleInv(int key);
        void AddItem (Item itemInst);
        void SetInvSlot (Vector2 cursorPos, int invRows, int invColumns, int slotSize);
        int GetInvSlot();
        int UseItem ();

        Rectangle GetInvRect(){
            return invRect;
        };
    private:
        vector<Item> items;
        bool invState;
        int clickedSlot = -1;
        const int invRows = 4;
        const int invColumns = 6;
        const int slotSize = 30;
        const Rectangle invRect = {70, 30, 180, 120};
};
