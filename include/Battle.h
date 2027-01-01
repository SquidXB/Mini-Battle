#pragma once

#include <iostream>
#include <string>

class Player;
class Enemy;

struct Battle {
    Player* player;
    Enemy* enemy;
    static void runBattle(Player* player, Enemy* enemy);
    static void playerTurn(Player* player, Enemy* enemy);
    static void playerAttack(Player* player, Enemy* enemy);
    static void playerUsePotion(Player* player, Enemy* enemy);
    static void playerHeal(Player* player, std::string& potion);
    static void playerStrength(Player* player, std::string& potion);
    static void enemyTurn(Player* player, Enemy* enemy);
    static void enemyAttack(Player* player, Enemy* enemy);
    static void viewStats(Player* player, Enemy* enemy);
    static void updatePlayerStats(Player* player);
    static void checkPlayerLevelUp(Player* player);
};