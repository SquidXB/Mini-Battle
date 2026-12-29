#pragma once

#include <iostream>
#include <vector>
#include <string>

class Player;

class Enemy {
private:
    std::string name;
    int health;
    int maxHealth;
    int attackDmg;
    Player* player;
public:
    Enemy();
    ~Enemy();
    void attack();
    std::string& getName();
    int& getHealth();
    int& getMaxHealth();
    int& getAttackDmg();
    std::string generateDrop();
    std::pair<int, std::vector<std::string>> dropLoot();
};
