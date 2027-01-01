#include <iostream>
#include <algorithm>
#include "../include/Battle.h"
#include "../include/Player.h"
#include "../include/Enemy.h"
#include "../include/Utils.h"

class Player;
class Enemy;
static int choice, minRange = 0, maxRange;

void Battle::viewStats(Player* player, Enemy* enemy) {
    std::cout << player->getName() << ": Level " << player->getLevel() << " Knight" << std::endl << "HP: " << player->getHealth() << "/" << player->getMaxHealth() << std::endl << "DMG: " << player->getDmg() << std::endl;
    std::cout << std::endl;
    std::cout << enemy->getName() << ": Level x " << enemy->getName() << std::endl << "HP: " << enemy->getHealth() << "/" << enemy->getMaxHealth() << std::endl << "DMG: x" << std::endl;
    std::cout << std::endl;
    std::cout << "1. Attack" << std::endl << "2. Use Potion" << std::endl << "3. View Stats" << std::endl << "4. Run" << std::endl;
}

void Battle::playerTurn(Player* player, Enemy* enemy) {
    choice = 0;
    while (choice != 1 && choice != 4) {
    std::cout << "Choose a move: ";
    std::cin >> choice;
    switch (choice) { 
        case 1: 
            Battle::playerAttack(player, enemy);
            break;  //call player's attack & add modifier of utils, return from utils # of dmg points to deduct from enemy, add message to tell how much damage
        case 2:
            Battle::playerUsePotion(player, enemy);
            break;    //call player's heal (eventually if they have potions), & add rand to see if successful & for how much, add message
        case 3: 
            Battle::viewStats(player, enemy);
            break;
        case 4:
            std::cout << player->getName() << " has run away!" << std::endl; 
            return;
        default: 
            std::cout << "Invalid input. Try again!" << std::endl;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            Battle::playerTurn(player, enemy);
        }
    }
}

void Battle::playerAttack(Player* player, Enemy* enemy) {
    double critBonus = 1;
    Utils::randomNum(1, 100) <= player->getCritChance() ? critBonus = 1.75 : critBonus = 1;
    int dmgDealt = (((player->getMinDmg() + (player->getLevel() / 5)) + Utils::randomNum(minRange, maxRange)) * player->getStrengthBonus()) * critBonus;
    enemy->getHealth() -= dmgDealt;
    player->getStrengthBonus() = 1.0;
    if (critBonus > 1) {
        std::cout << "Critical Hit!" << std::endl;
    }
    critBonus = 1;
    std::cout << "Attacked " << enemy->getName() << " for " << dmgDealt << " dmg!" << std::endl;
}

void Battle::playerUsePotion(Player* player, Enemy* enemy) {
    const std::vector<std::string> potions = {"Health I", "Health II", "Strength I", "Strength II"};
    std::string choiceP = "";
    bool potionUsed = false;
    std::cout << "Available potions:" << std::endl;
        for (std::string s : potions) {
            if (player->getInventory()[s] == 1) {
                std::cout << s << std::endl;
            }
            else if (player->getInventory()[s] > 1) {
                std::cout << s << " x " << player->getInventory()[s] << std::endl;
            }
        }

        while ((std::find(potions.begin(), potions.end(), choiceP) == potions.end()) || potionUsed == false) {
            std::cout << "Which would you like to use? (or back to return) ";
            std::getline(std::cin >> std::ws, choiceP);
            if (choiceP == "back") {
                return;
            }
            else if (choiceP == "Health I" || choiceP == "Health II") {
                if (player->getInventory()[choiceP] == 0) {
                    std::cout << "You don't have enough of this potion. Try again!" << std::endl;
                    std::cin.clear();
                }
                else if (player->getHealth() == player->getMaxHealth()) {
                    std::cout << "You're already at max health!" << std::endl;
                    std::cin.clear();
                }
                else {
                    Battle::playerHeal(player, choiceP);
                    potionUsed = true;
                }
            }
            else if (choiceP == "Strength I" || choiceP == "Strength II") {
                if (player->getInventory()[choiceP] == 0) {
                    std::cout << "You don't have enough of this potion. Try again! " << std::endl;
                    std::cin.clear();
                }
                else if (player->getStrengthBonus() > 1.0) {
                    std::cout << "You already have a strength bonus active!" << std::endl;
                    std::cin.clear();
                }
                else {
                    Battle::playerStrength(player, choiceP);
                    potionUsed = true;
                }
            }
            else {
                std::cout << "Invalid choice. Try again!" << std::endl;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
            }
        } 
}

void Battle::playerHeal(Player* player, std::string& potion) {
    int posHealth;
    if (potion == "Health I") {
            posHealth = Utils::randomNum(5, 10);
    }     
    else {
            posHealth = Utils::randomNum(7, 15);
    }
    player->getHealth() + posHealth > player->getMaxHealth() ? player->getHealth() = player->getMaxHealth() : player->getHealth() += posHealth; //checks if posHeal does too much
    std::cout << "Healed " << player->getName() << " for " << posHealth << "!" << std::endl;
    player->getInventory()[potion]--;
}

void Battle::playerStrength(Player* player, std::string& potion) {
    if (potion == "Strength I") { 
        player->getStrengthBonus() = 1.25;
        std::cout << player->getName() << " feels a bit stronger." << std::endl;
    }
    else {
        player->getStrengthBonus() = 1.5;
        std::cout << player->getName() << " feels a lot stronger!" << std::endl;
    }
    player->getInventory()[potion]--;
}

void Battle::enemyTurn(Player* player, Enemy* enemy) {
    int enemyMove = Utils::randomNum(1, 1);
    switch (enemyMove) {
        case 1:
            Battle::enemyAttack(player, enemy);
            return;
        /*case 2:
            return;
        case 3:
            return;*/
    }
}

void Battle::enemyAttack(Player* player, Enemy* enemy) {
    int dmgDealt = enemy->getAttackDmg() + Utils::randomNum(0, 2);
    player->getHealth() -= dmgDealt;
    std::cout << "Attacked " << player->getName() << " for " << dmgDealt << " dmg!" << std::endl;
}

void Battle::runBattle(Player* player, Enemy* enemy) {
    Battle::updatePlayerStats(player);
    choice = 0;
    std::cout << "Battle has begun!" << std::endl;
    while (((player->getHealth() > 0) && (enemy->getHealth()) > 0) && choice != 4) {
        Battle::viewStats(player, enemy);
        Battle::playerTurn(player, enemy);
        if (choice != 4 && enemy->getHealth() > 0) {
            std::cout << std::endl << "Enemy's turn:" << std::endl;
            Battle::enemyTurn(player, enemy);
        }
    }
    std::cout << "Battle has ended!" << std::endl;
    if (player->getHealth() <= 0) {
        //Battle loss
        std::cout << "You have perished." << std::endl;
    }
    else if (choice == 4) {}
    else {
        //Battle win
        std::cout << "You have defeated the " << enemy->getName() << "! " << std::endl;
        std::pair<int, std::vector<std::string>> eDrops = enemy->dropLoot();    //Trying to add items to inv if exist, if not create & set to 1
        std::cout << "You gained " << eDrops.first << " xp!" << std::endl;
        player->getXp() += eDrops.first;
        for (std::string s : eDrops.second) {
            if (player->getInventory().find(s) != player->getInventory().end()) {
                player->getInventory()[s]++;
            }
            else {
                player->getInventory()[s] = 1;
            }
        }
        Battle::checkPlayerLevelUp(player);
    }
}

void Battle::updatePlayerStats(Player* player) {
    maxRange = player->getLevel() > 20 ? 5 : (player->getLevel() / 5) + 1;
    if (player->getLevel() == 20) {
        player->getMinDmg() = 10;
        player->getMaxHealth() = 200;
        player->getCritChance() = 5;
    }
    else {
        player->getMinDmg() = 5 + player->getLevel() / 4; //minDmg between 5-10
        player->getMaxHealth() = 100 + player->getLevel() * 5;
        player->getCritChance() = 1 + player->getLevel() / 5;
    }
}

void Battle::checkPlayerLevelUp(Player* player) {
    if (player->getXp() >= player->getXpRequirement()) {
        player->getLevel()++;
        player->getXp() -= player->getXpRequirement();
        player->getLevel() >= 20 ? player->getXpRequirement() = 500 : player->getXpRequirement() = 100 + player->getLevel() * 20;
        std::cout << player->getName() << " leveled up to level " << player->getLevel() << "!" << std::endl;
    }
    std::cout << "Xp to next level: " << player->getXpRequirement() - player->getXp() << std::endl;
}

/*
    Add drops & exp - EnemyDrops()
    Tell player if level up - utils/player checkLevelUp()
    ask if run again? - alr in functionality
    */