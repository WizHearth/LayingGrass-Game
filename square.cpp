#include "square.hpp"

#include <iostream>

using namespace std;

// Getters

std::string const Square::getCurrentSquare() {
    return currentSquare;
}

std::string const Square::getCurrentSquareColored() {
    return currentColor + currentSquare + initialColor;
}

std::string const Square::getEmptySquare() {
    return emptySquare;
}

int const Square::getPlayerNbr() {
    return m_playerNbr;
}

std::string const Square::getCurrentColor() {
    return currentColor;
}

std::string const Square::getExchangeSquare() {
    return exchangeSquare;
}

std::string const Square::getStoneSquare() {
    return stoneSquare;
}

std::string const Square::getStonedSquare() {
    return stonedSquare;
}

std::string const Square::getRobberySquare() {
    return robberySquare;
}


void Square::changeCurrentSquareToLetterRound(std::string color, int roundNbr, int playerNum) {
    currentColor = color;
    m_playerNbr = playerNum;
    char letterRound;
    letterRound = 'a' + roundNbr;
    string letterRoundString(1,letterRound);
    currentSquare = letterRoundString;
}

void Square::changeCurrentSquareToPlayerNbr(std::string color, int playerNbr) {
    currentColor = color;
    m_playerNbr = playerNbr;
    currentSquare = to_string(m_playerNbr);
}

void Square::changeCurrentSquareToExchangeSquare() {
    currentColor = initialColor;
    currentSquare = exchangeSquare;
}

void Square::changeCurrentSquareToStoneSquare() {
    currentColor = initialColor;
    currentSquare = stoneSquare;
}

void Square::changeCurrentSquareToStonedSquare() {
    currentColor = initialColor;
    currentSquare = stonedSquare;
}

void Square::changeCurrentSquareToRobberySquare() {
    currentColor = initialColor;
    currentSquare = robberySquare;
}

void Square::changeCurrentSquareToEmptySquare() {
    currentColor = initialColor;
    currentSquare = emptySquare;
}

void Square::changeCurrentSquareColor(std::string color) {
    currentColor = color;
}

void Square::changeCurrentSquarePlayerNbr(int playerNbr) {
    m_playerNbr = playerNbr;
}