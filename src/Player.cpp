#include "../include/Player.h"
#include <iostream>

Player::Player(const std::string name)
    : name(name), health(100), maxHealth(100), minDmg(5), maxDmg(20), strengthBonus(1.0), level(1), xp(0), attackDmg(5), 
    inventory({{"Health I", 0}, {"Health II", 2}, {"Strength I", 1}, {"Strength II", 0}}) {
        // std::cout << name << " created!" << std::endl;
    }

Player::~Player() {
    std::cout << name << " has been defeated!" << std::endl;
}

void Player::healSelf() {
    std::cout << "Healed " << name << "!" << std::endl;
}

std::string& Player::getName() {
    return name;
}

int& Player::getHealth() {
    return health;
}

int& Player::getMaxHealth() {
    return maxHealth;
}

int& Player::getLevel() {
    return level;
}

int& Player::getXp() {
    return xp;
}

int& Player::getDmg() {
    return attackDmg;
}

int& Player::getMinDmg() {
    return minDmg;
}

int& Player::getMaxDmg() {
    return maxDmg;
}

int& Player::getCritChance() {
    return critChance;
}

double& Player::getStrengthBonus() {
    return strengthBonus;
}

std::map<std::string, int>& Player::getInventory() {
    return inventory;
}

void Player::inventoryContents() {
    for (auto const& p : inventory) {
        if (p.second == 0) {
            continue;
        }
        else if (p.second == 1) {
            std::cout << p.first << std::endl;
        }
        else {
            std::cout << p.first << " x " << p.second << std::endl;
        }
    }
}