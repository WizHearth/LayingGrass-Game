#ifndef TILE_H
#define TILE_H

#include <vector>
#include <string>

class Square;
class Player;

class Tile {
private:
    std::vector<std::vector<int>> m_Tile;

public:
    Tile(int lineNbr);

    int rows() const;
    int cols() const;


    static std::vector<std::vector<int>> rotateMath(const std::vector<std::vector<int>> &m);
    static std::vector<std::vector<int>> flipMath(const std::vector<std::vector<int>> &m);
    static std::vector<std::vector<int>> Compact(const std::vector<std::vector<int>> &m);

    void flipTile();
    void rotateTileClockwise();
    void rotateTileAntiClockwise();
    bool canBePlayed(std::vector<std::vector<Square>>& board, int playerNbr, const std::string& playerColor);
    bool canBePlaced(std::vector<std::vector<Square>>& board, int x, int y, int playerNbr, const std::string& playerColor);
    void placeTile(std::vector<std::vector<Square>>& board, Player& currentPlayer, int roundNbr);
    void displayTile() const;
    std::string toString() const;
};

#endif // TILE_H
