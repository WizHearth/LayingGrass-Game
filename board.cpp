#include "board.hpp"

#include <iostream>
#include <cstdlib>
#include <ctime>


using namespace std;

Board::Board(const int n, const int nbrExchangeSquares, const int nbrStonesSquares, const int nbrRobberySquares) {
    srand(time(nullptr)); // Fait en sorte que les randoms ne soient pas toujours
                               // les memes en changeant la "seed" de depart, on utilise
                               // l'heure actuelle comme point de depart du ramdom
    for (int i = 0; i < n; i++) {
        std::vector<Square> row;
        for (int j = 0; j < n; j++) {
            row.push_back(Square());
        }
        m_board.push_back(row);
    }

    // Place les Exchange squares
    int x, y;
    for (int i = 0; i < nbrExchangeSquares; i++) {
        do {
            x = rand() % (n - 2) + 1;
            y = rand() % (n - 2) + 1;
        } while (m_board[y][x].getCurrentSquare() != "."
            || m_board[y+1][x].getCurrentSquare() != "."
            || m_board[y-1][x].getCurrentSquare() != "."
            || m_board[y][x+1].getCurrentSquare() != "."
            || m_board[y][x-1].getCurrentSquare() != ".");
        m_board[y][x].changeCurrentSquareToExchangeSquare();
    }

    // Place les Stone squares
    for (int i = 0; i < nbrStonesSquares; i++) {
        do {
            x = rand() % (n - 2) + 1;
            y = rand() % (n - 2) + 1;
        } while (m_board[y][x].getCurrentSquare() != "."
            || m_board[y+1][x].getCurrentSquare() != "."
            || m_board[y-1][x].getCurrentSquare() != "."
            || m_board[y][x+1].getCurrentSquare() != "."
            || m_board[y][x-1].getCurrentSquare() != ".");
        m_board[y][x].changeCurrentSquareToStoneSquare();
    }

    // Place les Robbery squares
    for (int i = 0; i < nbrRobberySquares; i++) {
        do {
            y = rand() % (n - 2) + 1;
            x = rand() % (n - 2) + 1;
        } while (m_board[y][x].getCurrentSquare() != "."
            || m_board[y+1][x].getCurrentSquare() != "."
            || m_board[y-1][x].getCurrentSquare() != "."
            || m_board[y][x+1].getCurrentSquare() != "."
            || m_board[y][x-1].getCurrentSquare() != ".");
        m_board[y][x].changeCurrentSquareToRobberySquare();
    }
}


std::vector<std::vector<Square>>& Board::getBoard() {
    return m_board;
}


void Board::displayBoard() {
    cout << " ";
    for (int i = 0; i < m_board.size(); i++) {
        if (i < 9) {cout << "  " << i + 1;}
        else {cout << " " << i + 1;}
        if (i == 9) {cout << " ";}
        if (i == 19) {cout << " ";}
    }
    cout << endl;

    for (int i = 0; i < m_board.size(); i++) {
        char letterCol = 'A' + i;
        cout << letterCol;

        for (int j = 0; j < m_board[i].size(); j++) {
            if (j < 10) {cout << "  " << m_board[i][j].getCurrentSquareColored();}
            else {cout << " " << m_board[i][j].getCurrentSquareColored() << " ";}
            if (j == 9) {cout << " |";}
            if (j == 19 && m_board.size() > 20) {cout << "|";}
        }
        cout << endl;
        if (i == 9 || (i == 19 && m_board.size() > 20)) {
            cout << "  ";
            for (int j = 0; j < m_board[i].size(); j++) {
                if (j < 9) {cout << " _ ";}
                else {cout << " _ ";}
                if (j == 19 || j == 9) {cout << " ";}
            }
            cout << endl;
        }
    }
}


bool Board::canBePlacedFirstTile(int x, int y) {
    if (m_board[x][y].getCurrentSquare() != m_board[x][y].getEmptySquare()) {
        return false;
    };

    // arrondir x et y a la dizaine d'en dessous
    int roundedDownX;
    if (x == 0) {
        roundedDownX = 0;
    } else {
        x++;
        roundedDownX = ((x - 1) / 10) * 10;
    }

    int roundedDownY;
    if (y == 0) {
        roundedDownY = 0;
    } else {
        y++;
        roundedDownY = ((y - 1) / 10) * 10;
    }

    // arrondir x et y a la dizaine d'au dessus
    int roundedUpX;
    if (x % 10 == 0) {
        roundedUpX = x;
    } else {
        roundedUpX = (x / 10) * 10 + 10;
    }

    int roundedUpY;
    if (y % 10 == 0) {
        roundedUpY = y;
    } else {
        roundedUpY = (y / 10) * 10 + 10;
    }

    // Test du terrain choisi
    for (int i = roundedDownX; i < roundedUpX; i++) {
        for (int j = roundedDownY; j < roundedUpY; j++) {
            if (m_board[i][j].getCurrentSquare() == to_string(m_board[i][j].getPlayerNbr())) {
                return false;
            }
        }
    }
    return true;
}


void Board::placeStoneSquare() {
    displayBoard();
    int x, y;
    char xChar;
    cout << "You found a stone square!" << endl << "Let's place it." << endl;

    do {
        do {
            cout << "   ꕥ Choose a line:" << endl;
            cout << "       \033[38;5;203m➺\033[0m ";
            cin >> xChar;
            cin.clear();
            cin.ignore();
            xChar = toupper(xChar);
        } while (!isalpha(xChar) || xChar < 'A' || int(xChar) >= getBoard().size() + 65);
        x = int(xChar) - 65;

        do {
            cout << "   ꕥ Choose a column:" << endl;
            cout << "       \033[38;5;203m➺\033[0m ";
            cin >> y;
            cin.clear();
            cin.ignore();
        } while (cin.fail() || y < 1 || y > getBoard().size());
        y -= 1;

        if (m_board[x][y].getCurrentSquare() != m_board[x][y].getEmptySquare()) {
            cout << "\033[31m ⚠︎ This square is already occupied, pick an empty spot.\033[0m" << endl;
        }
    } while (m_board[x][y].getCurrentSquare() != m_board[x][y].getEmptySquare());

    m_board[x][y].changeCurrentSquareToStonedSquare();
}


void Board::useRobberySquare(Player currentPlayer) {
    displayBoard();
    string currentPlayerColor = currentPlayer.getColor();
    int x, y;
    char xChar;
    bool testBounds;
    cout << "You found a robbery square! ⛏" << endl;
        cout << "Choose a square to pick." << endl;

    do {
        testBounds = true;
        do {
            cout << "   ꕥ Choose a line:" << endl;
            cout << "       \033[38;5;203m➺\033[0m ";
            cin >> xChar;
            cin.clear();
            cin.ignore();
            xChar = toupper(xChar);
        } while (!isalpha(xChar) || xChar < 'A' || int(xChar) >= getBoard().size() + 65);
        x = int(xChar) - 65;

        do {
            cout << "   ꕥ Choose a column:" << endl;
            cout << "       \033[38;5;203m➺\033[0m ";
            cin >> y;
            cin.clear();
            cin.ignore();
        } while (cin.fail() || y < 1 || y > getBoard().size());
        y -= 1;

        if (x < 0 || x >= m_board.size() || y < 0 || y >= m_board[0].size()) {
            cout << "\033[31m ⚠︎ This is out of bounds! Try again.\033[0m" << endl;
            testBounds = false;
            continue;
        }
        if (m_board[x][y].getCurrentColor() == currentPlayerColor) {
            cout << "\033[31m ⚠︎ You can't pick your own square!! Try again.\033[0m" << endl;
            testBounds = false;
            continue;
        }
        if (m_board[x][y].getCurrentSquare() != "a"
            && m_board[x][y].getCurrentSquare() != "b"
            && m_board[x][y].getCurrentSquare() != "c"
            && m_board[x][y].getCurrentSquare() != "d"
            && m_board[x][y].getCurrentSquare() != "e"
            && m_board[x][y].getCurrentSquare() != "f"
            && m_board[x][y].getCurrentSquare() != "g"
            && m_board[x][y].getCurrentSquare() != "h"
            && m_board[x][y].getCurrentSquare() != "i") {
            cout << "\033[31m ⚠︎ This is not a player's square! Try again.\033[0m" << endl;
            testBounds = false;
            continue;
        }
    } while (testBounds == false);

    m_board[x][y].changeCurrentSquareColor(currentPlayerColor);
    m_board[x][y].changeCurrentSquarePlayerNbr(currentPlayer.getNbr());
}


bool Board::checkBonusSquare(Player currentPlayer) {
    int playerNbr = currentPlayer.getNbr();

    for (int i = 0; i < m_board.size(); i++) {
        for (int j = 0; j < m_board.size(); j++) {
            if (m_board[i][j].getCurrentSquare() == m_board[i][j].getExchangeSquare()
                || m_board[i][j].getCurrentSquare() == m_board[i][j].getStoneSquare()
                || m_board[i][j].getCurrentSquare() == m_board[i][j].getRobberySquare())
                if (m_board[i-1][j].getPlayerNbr() == playerNbr
                    && m_board[i][j-1].getPlayerNbr() == playerNbr
                    && m_board[i][j+1].getPlayerNbr() == playerNbr
                    && m_board[i+1][j].getPlayerNbr() == playerNbr) {
                    return true;
                }
        }
    }

    return false;
}