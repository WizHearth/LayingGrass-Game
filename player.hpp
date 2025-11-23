#ifndef LAYINGGRASS_PLAYER_HPP
#define LAYINGGRASS_PLAYER_HPP
#include <string>

#include "game.hpp"

class Game;

class Player {
private:
    int m_playerNbr;
    std::string m_name;
    int m_nbrCoupons = 1;
    std::string m_color = "\033[30m";
    int m_territoryWidth;
    int m_squareNbr;
public:
    Player(){}
    Player(int playerNbr, Game &game);
    std::string getColor();
    int getNbr();
    std::string getName();
    int getNbrCoupons();
    void setNbrCoupons(int nbrCoupons);
    int getTerritoryWidth();
    void setSquareNbr(int squareNbr);
    void setTerritoryWidth(int territoryWidth);
    int getSquareNbr();
};

#endif //LAYINGGRASS_PLAYER_HPP