#ifndef LAYINGGRASS_SQUARE_HPP
#define LAYINGGRASS_SQUARE_HPP
#include <string>

class Square {
private:
    std::string emptySquare = ".";
    std::string exchangeSquare = "E";
    std::string stoneSquare = "S";
    std::string stonedSquare = "■";
    std::string robberySquare = "R";
    int m_playerNbr;
    std::string currentColor = "\033[0m";
    std::string initialColor = "\033[0m";
    std:: string currentSquare = emptySquare;
public:
    Square(){}
    std::string const getCurrentSquare();
    std::string const getCurrentSquareColored();
    std::string const getEmptySquare();
    std::string const getCurrentColor();
    std::string const getExchangeSquare();
    std::string const getStoneSquare();
    std::string const getStonedSquare();
    std::string const getRobberySquare();
    int const getPlayerNbr();
    void changeCurrentSquareToLetterRound(std::string color, int roundNbr, int playerNum);
    void changeCurrentSquareToPlayerNbr(std::string color, int playerNbr);
    void changeCurrentSquareToExchangeSquare();
    void changeCurrentSquareToStoneSquare();
    void changeCurrentSquareToStonedSquare();
    void changeCurrentSquareToRobberySquare();
    void changeCurrentSquareToEmptySquare();
    void changeCurrentSquareColor(std::string color);
    void changeCurrentSquarePlayerNbr(int playerNbr);
};

#endif //LAYINGGRASS_SQUARE_HPP