#include "Inventory.h"
#include <raylib.h>
#include "Item.h"
#include <vector>

using namespace std;

void Inventory::ToggleInv(int key) {
    if (IsKeyReleased(KEY_TAB) || IsKeyReleased(KEY_I)) {
        invState = !invState;
    }
}

void Inventory::AddItem(Item itemInst) {
    items.push_back(itemInst);
}

void Inventory::SetInvSlot (Vector2 cursorPos, int invRows, int invColumns, int slotSize) {
    cursorPos = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        for(int i = 0; i < invRows; i++){
            for(int j = 0; j < invColumns; j++){
                double x = 70.0 + static_cast<double>(slotSize * j);
                double y = 30 + static_cast<double>(slotSize * i);

                Rectangle slot = {float(x), float(y), float(slotSize), float(slotSize)};

                if (CheckCollisionPointRec(cursorPos, slot)) {
                    clickedSlot = j + i * invRows;
                }
            }
        }
    }
}

int Inventory::UseItem(){
    return items.at(clickedSlot).GetAttribute();
}

int Inventory::GetInvSlot() {
    return clickedSlot;
}
