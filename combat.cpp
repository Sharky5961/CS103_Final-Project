#pragma once
#include <vector>
#include <raylib.h>
#include <string>
#include <Inventory.h>
#include <combat.h>

void Combattant::Turn(Vector2 cursorPos, Inventory& inventory) {
    int HP = GetHealth();
    int enemyHP = GetEnemyHP();
    int enemyDam = GetEnemyDam();
    int damage = GetDamage();
    Rectangle attackButton = GetButton();
    if (inventory.GetState() == true) {
        int attr = inventory.UseItem();
        if (attr >= 0) {
            HP += attr;
        }
        else{
            damage -= attr;
        }
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if(CheckCollisionPointRec(cursorPos, attackButton)) {
            enemyHP -= damage;
            if (enemyHP == 0) {
                status = Win;
            }
        }
    }
    HP -= enemyDam;
    if (health == 0) {
        status = Lose;
    }
}