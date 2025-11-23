#include "Tile.h"
#include "square.hpp"
#include "player.hpp"
#include <algorithm>
#include <sstream>
#include <iostream>

using namespace std;

Tile::Tile(int lineNbr) {
    std::ifstream file("../TilesList.txt");

    std::string line;
    int counter = 1;

    while (std::getline(file, line)) {
        if (counter == lineNbr) {
            std::istringstream iss(line);
            std::string segment;
            std::vector<std::vector<int>> shape;

            while (std::getline(iss, segment, ';')) {
                std::vector<int> row;

                for (char ch : segment) {
                    if (ch >= '0' && ch <= '9') {
                        row.push_back(ch - '0');
                    }
                }

                if (!row.empty()) {
                    shape.push_back(row);
                }
            }
            m_Tile = shape;
            break;
        }
        counter++;
    }
}

// Getters
int Tile::rows() const { return (int)m_Tile.size(); }
int Tile::cols() const { return m_Tile.empty() ? 0 : (int)m_Tile[0].size(); }

// ------- Transformations -------

void Tile::flipTile() {
    m_Tile = Compact(flipMath(m_Tile));
}

void Tile::rotateTileClockwise() {
    m_Tile = Compact(rotateMath(m_Tile));
}

void Tile::rotateTileAntiClockwise() {
    auto r = rotateMath(m_Tile);
    r = rotateMath(r);
    m_Tile = Compact(rotateMath(r)); // 3 rotations = 1 rotation anti-horaire
}

// ----------- calculs -----------

vector<vector<int>> Tile::rotateMath(const vector<vector<int>>& m) {
    if (m.empty()) return m;
    int R = (int)m.size(), C = (int)m[0].size();
    vector<vector<int>> out(C, vector<int>(R, 0));

    for (int i = 0; i < R; ++i)
        for (int j = 0; j < C; ++j)
            out[j][R - 1 - i] = m[i][j];
    return out;
}

vector<vector<int>> Tile::flipMath(const vector<vector<int>>& m) {
    vector<vector<int>> out = m;
    for (auto& row : out) {
        reverse(row.begin(), row.end());
    }
    return out;
}

vector<vector<int>> Tile::Compact(const vector<vector<int>>& m) {
    if (m.empty()) return m;
    int R = (int)m.size(), C = (int)m[0].size();
    int rmin = INT_MAX, rmax = INT_MIN, cmin = INT_MAX, cmax = INT_MIN;

    for (int i = 0; i < R; ++i)
        for (int j = 0; j < C; ++j)
            if (m[i][j]) {
                rmin = min(rmin, i);
                rmax = max(rmax, i);
                cmin = min(cmin, j);
                cmax = max(cmax, j);
            }

    if (rmax < rmin) return {{0}};

    vector<vector<int>> out(rmax - rmin + 1, vector<int>(cmax - cmin + 1, 0));
    for (int i = rmin; i <= rmax; ++i)
        for (int j = cmin; j <= cmax; ++j)
            out[i - rmin][j - cmin] = m[i][j];
    return out;
}

// --------- placement et vérification ----------
bool Tile::canBePlayed(vector<vector<Square>>& board, int playerNbr, const string& playerColor) {
    int boardRows = (int)board.size();
    if (boardRows == 0) return false;

    for (int i = 0; i <= boardRows - rows(); ++i) {
        for (int j = 0; j <= boardRows - cols(); ++j) {
            if (canBePlaced(board, i, j, playerNbr, playerColor)) {
                return true;
            }
        }
    }
    return false;
}

bool Tile::canBePlaced(vector<vector<Square>>& board, int x, int y, int playerNbr, const string& playerColor) {
    int boardSize = (int)board.size();
    if (x < 0 || y < 0 || x + rows() > boardSize || y + cols() > boardSize) {
        return false;
    }

    // Vérifier cases libres
    for (int i = 0; i < rows(); ++i) {
        for (int j = 0; j < cols(); ++j) {
            if (m_Tile[i][j] != 0) {
                string targetSquare = board[x + i][y + j].getCurrentSquare();
                if (targetSquare != "." && targetSquare != "E" && targetSquare != "S" && targetSquare != "R") {
                    return false;
                }
            }
        }
    }

    vector<pair<int, int>> directions = {{-1,0}, {1,0}, {0,-1}, {0,1}};
    bool touchesTerritory = false;
    bool touchesOtherPlayer = false;

    for (int i = 0; i < rows(); ++i) {
        for (int j = 0; j < cols(); ++j) {
            if (m_Tile[i][j] != 0) {
                int currentX = x + i;
                int currentY = y + j;

                for (auto [dx, dy] : directions) {
                    int nx = currentX + dx;
                    int ny = currentY + dy;

                    if (nx >= 0 && nx < boardSize && ny >= 0 && ny < boardSize) {
                        string adjacentColor = board[nx][ny].getCurrentColor();

                        if (adjacentColor == playerColor) {
                            touchesTerritory = true;
                        }
                        else if (!adjacentColor.empty() && adjacentColor != "\033[0m" && adjacentColor != playerColor) {
                            touchesOtherPlayer = true;
                        }
                    }
                }
            }
        }
    }

    return touchesTerritory && !touchesOtherPlayer;
}

void Tile::placeTile(vector<vector<Square>>& board, Player& currentPlayer, int roundNbr) {
    char xChar;
    int x;
    int y;
    cout << endl << "Let's place the tile!" << endl;
    do {
        do {
            cout << "   ꕥ Choose a line:" << endl;
            cout << "       \033[38;5;203m➺\033[0m ";
            cin >> xChar;
            xChar = toupper(xChar);
        } while (!isalpha(xChar) || xChar < 'A' || int(xChar) >= board.size() + 65);
        x = int(xChar) - 65;

        do {
            cout << "   ꕥ Choose a column:" << endl;
            cout << "       \033[38;5;203m➺\033[0m ";
            cin >> y;
            cin.clear();
            cin.ignore();
        } while (cin.fail() || y < 1 || y > board.size());

        y -= 1;
        if (canBePlaced(board, x, y, currentPlayer.getNbr(), currentPlayer.getColor()) == false) {
            cout << "\033[31m ⚠︎ The tile cannot be placed here, please choose another spot.\033[0m" << endl;
        }
    } while (canBePlaced(board, x, y, currentPlayer.getNbr(), currentPlayer.getColor()) == false);

    if (canBePlaced(board, x, y, currentPlayer.getNbr(), currentPlayer.getColor())) {
        for (int i = 0; i < rows(); ++i) {
            for (int j = 0; j < cols(); ++j) {
                if (m_Tile[i][j] != 0) {
                    string currentSquare = board[x + i][y + j].getCurrentSquare();

                    if (currentSquare == "E" || currentSquare == "S" || currentSquare == "R") {
                        board[x + i][y + j].changeCurrentSquareColor(currentPlayer.getColor());
                    }
                    board[x + i][y + j].changeCurrentSquareToLetterRound(currentPlayer.getColor(), roundNbr, currentPlayer.getNbr());
                }
            }
        }
    }
}

void Tile::displayTile() const {
    cout << toString();
}

string Tile::toString() const {
    stringstream ss;
    if (m_Tile.empty()) {
        ss << "Empty Tile\n";
        return ss.str();
    }

    for (size_t i = 0; i < m_Tile.size(); ++i) {
        for (int v : m_Tile[i]) {
            ss << (v ? "# " : ". ");
        }
        if (i + 1 < m_Tile.size()) // pas la dernière ligne
            ss << '\n';
    }
    return ss.str();
}