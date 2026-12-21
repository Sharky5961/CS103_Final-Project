#include "Box.h"
#include "raylib.h"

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

int Box::getEntity() {
    return entity;
}

void Box::setEntity(int entity) {
    this->entity = entity;
}
void Box::clearEntity() {
    this->entity = 0;
}

Texture2D Box::getImage() {
    return image;
}

void Box::setImage(const char* url) {
    image = LoadTexture(url);
}

void Box::clearImage() {
    UnloadTexture(image);
}
