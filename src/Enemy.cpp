#include "../include/Enemy.h"
#include "../include/Utils.h"
#include <iostream>

Enemy::Enemy()
    : name("Enemy"), health(100), maxHealth(100), attackDmg(5) {  //Health & Dmg will depend on type
        // std::cout << name << " created!" << std::endl;
    }

Enemy::~Enemy() {
    std::cout << name << " has been defeated!" << std::endl;
}

void Enemy::attack() {
    std::cout << "attacked player for " << attackDmg << "!" << std::endl;
}

std::string& Enemy::getName() {
    return name;
}

int& Enemy::getHealth() {
    return health;
}

int& Enemy::getMaxHealth() {
    return maxHealth;
}

int& Enemy::getAttackDmg() {
    return attackDmg;
}

std::string Enemy::generateDrop() {
    int num = Utils::randomNum(1, 100);
    std::string item = "Nothing";
    if (num <= 45 && num > 25) {
        item = "Health I";
    }
    else if (num <= 65) {
        item = "Damage I";
    }
    else if (num <= 80) {
        item = "Health II";
    }
    else if (num <= 90) {
        item = "Damage II";
    }
    else if (num < 99) {
        item = name + "'s Skull";
    }
    return item;
}

std::pair<int, std::vector<std::string>> Enemy::dropLoot() {
    std::pair<int, std::vector<std::string>> drops;
    drops.first = Utils::randomNum(10, 20);
    int dropCount = Utils::randomNum(0, 2);
    for (int i = 0; i < dropCount; i++) {
        std::string drop = generateDrop();
        if (drop != "Nothing") {
            drops.second.emplace_back(drop);
        }
    }
    return drops;
}
