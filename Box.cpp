#include "Box.h"

Box::Box() {}

Box::Box(int x, int y, int size) {
    box.x = x;
    box.y = y;
    box.width = size;
    box.height = size;
}

Rectangle Box::getRectangle() {
    return box;
}

bool Box::hasEntity() {
    if (entity == 0) {
        return false;
    }

    return true;
}

void Box::setEntity(int entity) {
    this->entity = entity;
}
void Box::clearEntity() {
    this->entity = 0;
}
