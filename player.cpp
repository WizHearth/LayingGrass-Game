#include "game.hpp"
#include "player.hpp"

#include <iostream>

using namespace std;

Player::Player(int playerNbr, Game &game) {
    m_playerNbr = playerNbr;

    cout << "               \033[38;5;41m༻❁༺\033[0m" << endl;
    cout << "   \033[38;5;215m-ˋˏ\033[0m Welcome to the game! \033[38;5;215mˎˊ-\033[0m" << endl;
    cout << endl;
    cout <<  "   ꕥ What's your name?" << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cin >> m_name;
    cout << endl;

    cout << "Hi " << m_name << "! Please pick a color :" << endl;

    cout << "       \033[38;5;203m➺\033[0m ";
    cout << "\033[38;5;196m" <<  "Red" << "\033[0m" << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cout << "\033[38;5;112m" <<  "Green" << "\033[0m" << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cout << "\033[38;5;227m" <<  "Yellow" << "\033[0m" << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cout << "\033[38;5;45m" <<  "Blue" << "\033[0m" << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cout << "\033[38;5;163m" <<  "Magenta" << "\033[0m" << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cout << "\033[38;5;211m" <<  "Pink" << "\033[0m" << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cout << "\033[38;5;90m" <<  "Purple" << "\033[0m" << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cout << "\033[38;5;229m" <<  "Cream" << "\033[0m" << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cout << "\033[38;5;94m" <<  "Chocolate" << "\033[0m" << endl;
    cout << endl;

    do {
        cout << "   ꕥ Type your choice:" << endl;
        cout << "       \033[38;5;203m➺\033[0m ";
        string playerChoiceColor;
        cin >> playerChoiceColor;

        for (char &c : playerChoiceColor) {
            c = tolower(c);
        }

        while (playerChoiceColor != "red"
            and playerChoiceColor != "green"
            and playerChoiceColor != "yellow"
            and playerChoiceColor != "blue"
            and playerChoiceColor != "magenta"
            and playerChoiceColor != "pink"
            and playerChoiceColor != "purple"
            and playerChoiceColor != "cream"
            and playerChoiceColor != "chocolate") {
            cout << endl << "\033[31m ⚠︎ Invalid choice, try again:" << endl;
            cout << "       \033[38;5;203m➺\033[0m ";
            cin >> playerChoiceColor;
            for (char &c : playerChoiceColor) {
                c = tolower(c);
            }
            }


        if (playerChoiceColor == "red") {
            m_color = "\033[38;5;196m";
        } else if (playerChoiceColor == "green") {
            m_color = "\033[38;5;112m";
        } else if (playerChoiceColor == "yellow") {
            m_color = "\033[38;5;227m";
        } else if (playerChoiceColor == "blue") {
            m_color = "\033[38;5;45m";
        } else if (playerChoiceColor == "magenta") {
            m_color = "\033[38;5;163m";
        } else if (playerChoiceColor == "pink") {
            m_color = "\033[38;5;211m";
        } else if (playerChoiceColor == "purple") {
            m_color = "\033[38;5;90m";
        } else if (playerChoiceColor == "cream") {
            m_color = "\033[38;5;229m";
        } else if (playerChoiceColor == "chocolate") {
            m_color = "\033[38;5;94m";
        }


    } while (game.testColorPlayer(m_color) == true);

    cout << endl;
    cout << m_color << "This is your color now!" << "\033[0m" << endl;
    this_thread::sleep_for(chrono::seconds(1));
    cout << endl;

};


std::string Player::getColor() {
    return m_color;
}

int Player::getNbr() {
    return m_playerNbr;
}

std::string Player::getName() {
    return m_name;
}

int Player::getNbrCoupons() {
    return m_nbrCoupons;
}

void Player::setNbrCoupons(int nbrCoupons) {
    m_nbrCoupons = nbrCoupons;
}

int Player::getTerritoryWidth() {
    return m_territoryWidth;
}

void Player::setTerritoryWidth(int territoryWidth) {
    m_territoryWidth = territoryWidth;
}

void Player::setSquareNbr(int squareNbr) {
    m_squareNbr = squareNbr;
}

int Player::getSquareNbr() {
    return m_squareNbr;
}