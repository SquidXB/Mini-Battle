#pragma once

#include <string>
#include <map>

class Enemy;

class Player {
private:
    std::string name;
    int health;
    int maxHealth;
    int level;
    int xp;
    int attackDmg;
    int minDmg;
    int maxDmg;
    double strengthBonus; //For strength potions
    int critChance;
    std::map<std::string, int> inventory;  //healing 1 & 2 (5-10, 15-25) dmg (1.05, 1.1), ...
    Enemy* enemy;

public:
    Player(const std::string name);
    ~Player();
    void healSelf();

    std::string& getName();
    int& getHealth();
    int& getMaxHealth();
    int& getLevel();
    int& getXp();
    int& getDmg();
    int& getMinDmg();
    int& getMaxDmg();
    int& getCritChance();
    double& getStrengthBonus();
    std::map<std::string, int>& getInventory();
    void inventoryContents();
};