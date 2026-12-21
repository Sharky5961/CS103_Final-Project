#pragma once
#include <vector>
#include <raylib.h>
#include <string>
#include <Inventory.h>

enum CombatState {
    Win,
    Lose
};

class Combattant{
    private:
        std::string name;
        int damage;
        int health;
        int enemyHP;
        int enemyDam;
        CombatState status;
        Rectangle attackButton {30, 30, 40, 20};
    
    public:
        std::string GetName(){
            return name;
        }
        int GetDamage(){
            return damage;
        }
        int GetHealth(){
            return health;
        }
        int GetEnemyHP(){
            return enemyHP;
        }
        int GetEnemyDam(){
            return enemyDam;
        }
        Combattant() {
            name = "pooblo";
            damage = 10;
            health = 100;
            enemyHP = 100;
            enemyDam = 10;
        }
        Combattant(std::string name, int damage, int health, int enemyHP){
            this->name = name;
            this->damage = damage;
            this->health = health;
            this->enemyHP = enemyHP;
            this->enemyDam = enemyDam;
        }
        Rectangle GetButton(){
            return attackButton;
        }
        void Turn(Vector2 cursorPos, Inventory& inventory);

};

