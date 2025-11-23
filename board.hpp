#ifndef LAYINGGRASS_BOARD_HPP
#define LAYINGGRASS_BOARD_HPP
#include <vector>

#include "player.hpp"
#include "square.hpp"

class Board {
private:
    std::vector<std::vector<Square>> m_board;
public:
    Board(){}
    Board(const int n, const int nbrExchangeSquares, const int nbrStonesSquares, const int nbrRobberySquares);
    std::vector<std::vector<Square>>& getBoard();
    void displayBoard();
    bool canBePlacedFirstTile(int x, int y);
    void placeStoneSquare();
    void useRobberySquare(Player currentPlayer);
    bool checkBonusSquare(Player currentPlayer);
};

#endif //LAYINGGRASS_BOARD_HPP