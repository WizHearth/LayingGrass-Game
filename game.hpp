#ifndef LAYINGGRASS_GAME_HPP
#define LAYINGGRASS_GAME_HPP
#include <iostream>
#include <list>
#include <vector>
#include <cmath>
#include <ctime>
#include <random>
#include <bits/stdc++.h>
#include <thread>

#include "player.hpp"
#include "board.hpp"
#include "Tile.h"

class Player;
class Board;

class Game {
private:
    std::vector<Player> playersList;
    std::list<Tile> tilesList;
public:
    Game(){}
    void launchGame();
    bool testColorPlayer(std::string colorTested);
    char mainMenu(Player* currentPlayer, int currentRound, Board& board);
    void displayTilesList();
    void exchangeCouponMenu(Player* currentPlayer, Board& board, bool& exchangeCouponUsed);
    void placeTileMenu(Player* currentPlayer, Tile &currentTile, Board& board, int currentRound);
};

#endif //LAYINGGRASS_GAME_HPP