#include "game.hpp"
#include "player.hpp"

using namespace std;

void Game::launchGame() {
    cout << endl;
    cout << "\033[38;5;41m";
    cout << "   ┌─────────────❀*̥˚──────────────────❀*̥˚────────┐" << endl;
    cout << "   │   \033[38;5;215m﴾  Welcome to the Laying Grass game!  ﴿\033[38;5;41m    │" << endl;
    cout << "   └──────❀*̥˚─────────────────────────────❀*̥˚────┘" << endl;
    cout << "\033[0m";
    cout << endl;


    // Initialisation board

    cout << "   ꕥ How any players are you ☺ ?" << endl;
    int nbrPlayers;

    do {
        cout << "       \033[38;5;203m➺\033[0m ";
        cin >> nbrPlayers;
        if (cin.fail() || nbrPlayers < 2 || nbrPlayers > 9) {
            cout << "\033[31m ⚠︎ Please choose a number between 2 and 9!\033[0m";
            cout << endl;
            cin.clear();
            cin.ignore();
        }
    } while (cin.fail() || nbrPlayers < 2 || nbrPlayers > 9);
    cout << endl;

    int nbrExchangeSquares = ceil(nbrPlayers * 1.5);
    int nbrStoneSquares = ceil(nbrPlayers * 0.5);
    int nbrRobberySquares = nbrPlayers;

    int n;
    if (nbrPlayers < 5) {
        n = 20;
    } else {
        n = 30;
    }

    Board board(n, nbrExchangeSquares, nbrStoneSquares, nbrRobberySquares);

    board.displayBoard();

    // Initialisation tiles

    int nbrTiles = round(nbrPlayers * 10.67);

    vector<int> randomNumListTile;
    for (int i = 0; i < nbrTiles; i++) {
        randomNumListTile.push_back(i + 1);
    }
    random_device rd;
    mt19937 g(rd()); // permet d'initialiser le generateur de nombres random
    shuffle(randomNumListTile.begin(), randomNumListTile.end(), g);


    for (int i = 0; i < nbrTiles; i++) {
        Tile tile(randomNumListTile[i]);
        tilesList.push_back(tile);
    }

    displayTilesList();


    // Initialisation Players

    vector<int> randomNumList;
    for (int i = 0; i < nbrPlayers; i++) {
        randomNumList.push_back(i + 1);
    }
    shuffle(randomNumList.begin(), randomNumList.end(), g);

    for (int i = 0; i < nbrPlayers; i++) {
        cout << endl;
        if (i != 0) {
            cout << "Next Player !" << endl;
        }
        Player player(randomNumList[i], *this);
        playersList.push_back(player);

        // Placer la 1st tile
        board.displayBoard();
        cout << endl << "Pick a square to place your initial tile." << endl;
        char xChar;
        int x;
        int y;
        do {
            do {
                cout << "   ꕥ Choose a line:" << endl;
                cout << "       \033[38;5;203m➺\033[0m ";
                cin >> xChar;
                cin.clear();
                cin.ignore();
                xChar = toupper(xChar);
            } while (!isalpha(xChar) || xChar < 'A' || int(xChar) >= board.getBoard().size() + 65);
            x = int(xChar) - 65;

            do {
                cout << "   ꕥ Choose a column:" << endl;
                cout << "       \033[38;5;203m➺\033[0m ";
                cin >> y;
                cin.clear();
                cin.ignore();
            } while (cin.fail() || y < 1 || y > board.getBoard().size());

            y -= 1;
            if (board.canBePlacedFirstTile(x, y) == false) {
                if (board.getBoard()[x][y].getCurrentSquare() == board.getBoard()[x][y].getEmptySquare()) {
                    cout << "\033[31m ⚠︎ This territory already belongs to someone. Pick another one.\033[0m" << endl;
                } else {
                    cout << "\033[31m ⚠︎ You can't place your first tile on a Bonus square, choose somewhere else.\033[0m" << endl;
                }
            }
        } while (board.canBePlacedFirstTile(x, y) == false);
        board.getBoard()[x][y].changeCurrentSquareToPlayerNbr(player.getColor(), player.getNbr());
    }


    // Tours de jeu
    for (int i = 0; i < 10; i++) {
        // Tours des joueurs
        for (int j = 0; j < nbrPlayers; j++) {
            board.displayBoard();
            cout << endl;
            // tour d'un joueur
            Player *currentPlayer;
            for (int k = 0; k < playersList.size(); k++) {
                if (playersList[k].getNbr() == j + 1) {
                    currentPlayer = &playersList[k];
                }
            }

            bool exchangeCouponUsed = false;

            char playerChoice;
            char goBack;
            playerChoice = mainMenu(currentPlayer, i, board);
            bool turnIsOver = false;

            while (!turnIsOver) {
                switch (playerChoice) {
                    case 'D': {
                        displayTilesList();
                        do {
                            cout << "   ꕥ Type 'B' to go back:" << endl;
                            cout << "       \033[38;5;203m➺\033[0m ";
                            cin >> goBack;
                            goBack = toupper(goBack);
                        } while (goBack != 'B');
                        playerChoice = mainMenu(currentPlayer, i, board);
                        break;
                    }

                    case 'E': {
                        if (exchangeCouponUsed == true) {
                            cout << endl << "\033[31m ⚠︎ You've already use a coupon.\033[0m" << endl << "Wait for your next turn!" << endl;
                            playerChoice = mainMenu(currentPlayer, i, board);
                            break;
                        } else if (currentPlayer->getNbrCoupons() == 0) {
                            cout << endl << "\033[31m ⚠︎ Sorry, you don't have any coupon,\033[0m" << endl << "press 'B' to go back: " << endl;
                            do {
                                cout << "Type 'B' to go back: " << endl;
                                cin >> goBack;
                            } while (goBack != 'B');
                            playerChoice = mainMenu(currentPlayer, i, board);
                        } else {
                            bool exchangeCouponIsPossible = false;
                            for (int k = 0; k < board.getBoard().size(); k++) {
                                for (int l = 0; l < board.getBoard().size(); l++) {
                                    if (board.getBoard()[k][l].getCurrentColor() != currentPlayer->getColor()
                                        && board.getBoard()[k][l].getCurrentColor() != "\033[0m") {
                                        exchangeCouponIsPossible = true;
                                        }
                                    if (board.getBoard()[k][l].getCurrentSquare() == board.getBoard()[k][l].getStonedSquare()) {
                                        exchangeCouponIsPossible = true;
                                    }
                                }
                            }

                            if (exchangeCouponIsPossible) {
                                exchangeCouponMenu(currentPlayer, board, exchangeCouponUsed);
                                playerChoice = mainMenu(currentPlayer, i, board);
                            } else {
                                cout << endl << "\033[31m ⚠︎ Sorry, the exchange coupon is not usable for now,\033[0m"
                                        << endl << "press 'B' to go back: " << endl;
                                do {
                                    cout << "Type 'B' to go back: " << endl;
                                    cin >> goBack;
                                } while (goBack != 'B');
                                playerChoice = mainMenu(currentPlayer, i, board);
                            }
                        }
                        break;
                    }

                    case 'C': {
                        placeTileMenu(currentPlayer, tilesList.front(), board, i);
                        turnIsOver = true;
                        break;
                    }

                    default : {
                        cout << endl << "\033[31m ⚠︎ This choice is not possible. Please type 'D', 'E' or 'C'.\033[0m" << endl;
                        this_thread::sleep_for(chrono::seconds(3));
                        playerChoice = mainMenu(currentPlayer, i, board);
                        break;
                    }
                }
            }
        }
    }


    // Fin de partie
    board.displayBoard();
    cout << endl;
    cout << "            \033[38;5;41m༻❁༺\033[0m" << endl;
    cout << "   \033[38;5;215m-ˋˏ\033[0m Turns are over. \033[38;5;215mˎˊ-\033[0m" << endl << endl;
    cout << "Let’s check if players have some coupons left. 🎟" << endl
    << "If they do, they’ll be exchanged for 1x1 grass squares." << endl;
    this_thread::sleep_for(chrono::seconds(4));

    // On remplace les coupons par des tiles 1x1
    for (int i = 0; i < nbrPlayers; i++) {
        Player *currentPlayer;
        for (int j = 0; j < playersList.size(); j++) {
            if (playersList[j].getNbr() == i + 1) {
                currentPlayer = &playersList[j];
            }
        }

        if (currentPlayer->getNbrCoupons() == 0) {
            continue;
        } else {
            cout << endl << currentPlayer->getColor() << currentPlayer->getName() << "\033[0m, you have " << currentPlayer->getColor() <<  currentPlayer->getNbrCoupons()
            << "\033[0m coupon left." << endl << endl;
            this_thread::sleep_for(chrono::seconds(2));
            for (int j = 0; j < currentPlayer->getNbrCoupons(); j++) {
                board.displayBoard();
                Tile tile(1); // remplacer par une tile 1x1
                tile.placeTile(board.getBoard(), *currentPlayer, 10);
            }
        }
    }

    // On test le plus gros carré
    int biggestWidth = 0;
    Player winner;
    vector<Player> winnerList;

    for (int i = 0; i < nbrPlayers; i++) {
        int counterWidth = 0;
        playersList[i].setTerritoryWidth(0);

        for (int x = 0; x < board.getBoard().size(); x++) {
            for (int y = 0; y < board.getBoard()[x].size(); y++) {
                while (x >= 0 && x < board.getBoard().size() && y >= 0 && y < board.getBoard()[0].size()
                    && board.getBoard()[x][y].getCurrentColor() == playersList[i].getColor()
                    && board.getBoard()[x][y + counterWidth].getCurrentColor() == playersList[i].getColor()
                    && board.getBoard()[x + counterWidth][y].getCurrentColor() == playersList[i].getColor()
                    && board.getBoard()[x + counterWidth][y + counterWidth].getCurrentColor() == playersList[i].getColor())
                    {
                    counterWidth++;
                    if (counterWidth + 1 > playersList[i].getTerritoryWidth()) {
                        playersList[i].setTerritoryWidth(counterWidth);
                    }
                }
                counterWidth = 0;
            }
        }

        if (playersList[i].getTerritoryWidth() >= biggestWidth) {
            biggestWidth = playersList[i].getTerritoryWidth();
            winnerList.push_back(playersList[i]);
        }
    }

    // On compte le nbr de carrés

    if (winnerList.size() > 1) {
        int biggestSquareNbr = 0;
        for (int i = 0; i < winnerList.size(); i++) {
            int squaresCounter = 0;

            for (int x = 0; x < board.getBoard().size(); x++) {
                for (int y = 0; y < board.getBoard()[x].size(); y++) {
                    if (board.getBoard()[x][y].getCurrentColor() == winnerList[i].getColor()) {
                        squaresCounter++;
                    }
                }
            }
            winnerList[i].setSquareNbr(squaresCounter);

            if (winnerList[i].getSquareNbr() == biggestSquareNbr) {
                cout << endl;
                cout << "\033[38;5;41m";
                cout << "   ┌─────────────❀*̥˚──────────────────❀*̥˚────────┐" << endl;
                cout << "       \033[38;5;215m﴾  Equality! Game is over, nobody won.  ﴿\033[38;5;41m" << endl;
                cout << "   └──────❀*̥˚─────────────────────────────❀*̥˚────┘" << endl;
                cout << "\033[0m";
                cout << endl;
                return;
            }

            if (winnerList[i].getSquareNbr() > biggestSquareNbr) {
                biggestSquareNbr = winnerList[i].getSquareNbr();
                winner = winnerList[i];
            }
        }
    } else {
        winner = winnerList[0];
    }



    board.displayBoard();

    cout << endl;
    cout << "\033[38;5;41m";
    cout << "   ┌─────────────❀*̥˚──────────────────❀*̥˚────────┐" << endl;
    cout << "               \033[38;5;215m﴾  The winner is " << winner.getColor() << winner.getName() << "\033[38;5;215m!!  ﴿\033[38;5;41m" << endl;
    cout << "   └──────❀*̥˚─────────────────────────────❀*̥˚────┘" << endl;
    cout << "\033[0m";
    cout << endl;
    if (winnerList.size() == 1) {
        cout << winner.getColor() << winner.getName() << "\033[0m's territory width is " << winner.getColor() << winner.getTerritoryWidth() << "\033[0m." << endl;
    } else {
        cout << winner.getColor() << winner.getName() << "\033[0m's territory width is " << winner.getColor() << winner.getTerritoryWidth() <<
            "\033[0m and his number of squares is " << winner.getColor() << winner.getSquareNbr() << "\033[0m." << endl;
    }
}


bool Game::testColorPlayer(string colorTested) {
    for (int i = 0; i < playersList.size(); i++) {
        if (playersList[i].getColor() == colorTested) {
            cout << endl << "\033[31m ⚠︎ This color has already been chosen by another player!\033[0m" <<
                    endl << "Please choose another one." << endl << endl;
            return true;
        }
    }
    return false;
}

char Game::mainMenu(Player *currentPlayer, int currentRound, Board &board) {
    char playerChoice;

    cout << endl;
    cout << "====== ROUND " << currentRound << " ======" << endl;
    cout << endl;
    cout << "            \033[38;5;41m༻❁༺\033[0m" << endl;
    cout << "   \033[38;5;215m-ˋˏ\033[0m It's " << currentPlayer->getName() << " turn! \033[38;5;215mˎˊ-\033[0m" << endl;
    this_thread::sleep_for(chrono::seconds(2));

    // Afficher le board
    cout << endl;
    board.displayBoard();
    cout << endl;

    // Afficher la première de la liste
    cout << "Here's your current tile:" << currentPlayer->getColor() << endl;
    if (!tilesList.empty()) {
        tilesList.front().displayTile();
    }
    cout << "\033[0m" << endl;

    cout << endl << "What do you want to do, " << currentPlayer->getColor() << currentPlayer->getName() << "\033[0m?" << endl;
    cout << "    \033[38;5;203m➺\033[0m ";
    cout << "Use your current tile ? (" << currentPlayer->getColor() <<"C\033[0m)" << endl;
    cout << "    \033[38;5;203m➺\033[0m ";
    cout << "Use an exchange tile coupon - " << currentPlayer->getNbrCoupons() << " available (" << currentPlayer->getColor() <<"E\033[0m)" << endl;
    cout << "    \033[38;5;203m➺\033[0m ";
    cout << "Display all the tiles in the queue (" << currentPlayer->getColor() <<"D\033[0m)" << endl << endl;;

    cout << "   ꕥ Type your choice:" << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cin >> playerChoice;
    playerChoice = toupper(playerChoice);

    return toupper(playerChoice);
}

void Game::displayTilesList() {
    cout << endl << "=== TILES QUEUE (" << tilesList.size() << " tiles) ===" << endl;

    const int TilesPerRow = 5;
    vector<vector<string>> allTiles; // [tile][ligne]

    // Converti chaque tile en vecteur de lignes
    for (auto &tile : tilesList) {
        string tileStr = tile.toString();
        vector<string> lines; // Va stocker chaque ligne de la tile
        stringstream ss(tileStr); // Converti string en flux pour lire ligne par ligne
        string line; // Variable temporaire pour chaque ligne

        while (getline(ss, line)) {
            if (!line.empty()) {
                lines.push_back(line);
            }
        }
        allTiles.push_back(lines);
    }
    // Afficher par groupes
    for (int group = 0; group < allTiles.size(); group += TilesPerRow) {
        // Calcule la dernière tile du groupe
        int groupEnd = min(group + TilesPerRow, (int)allTiles.size());

        cout << "\n───────────── Tiles " << (group + 1) << "-" << groupEnd << " ─────────────" << endl;

        for (int lineNum = 0; lineNum < 6; lineNum++) { // On suppose un max de 6 lignes par tile
            for (int tileNum = group; tileNum < groupEnd; tileNum++) { // Pour chaque tile dans le groupe
                if (lineNum < allTiles[tileNum].size()) { // Si cette tile a encore des lignes à afficher
                    cout << allTiles[tileNum][lineNum];
                } else {
                    // Ligne vide pour l'alignement
                    if (!allTiles[tileNum].empty()) {
                        cout << string(allTiles[tileNum][0].size(), ' ');
                    }
                }
                // Espace entre les tiles
                if (tileNum < groupEnd - 1) {
                    cout << "    ";
                }
            }
            // Passe à la ligne suivante après avoir affiché une ligne complète du groupe
            cout << endl;
        }
    }
}

void Game::placeTileMenu(Player* currentPlayer, Tile &currentTile, Board& board, int currentRound) {
    cout << endl << "=== \033[38;5;41m෴⚘\033[0m PLACE TILE MENU \033[38;5;41m⚘෴\033[0m ===" << endl << endl;
    cout << "Here is the tile you chose:" << currentPlayer->getColor() << endl;
    currentTile.displayTile();
    cout << "\033[0m" << endl;

    char playerChoice;
    bool tilePlaced = false;

    while (!tilePlaced) {
        cout << endl << "What do you want to do with it?" << endl;
        cout << "    \033[38;5;203m➺\033[0m ";
        cout << "Flip the tile (" << currentPlayer->getColor() <<"F\033[0m)" << endl;
        cout << "    \033[38;5;203m➺\033[0m ";
        cout << "Rotate the tile (" << currentPlayer->getColor() <<"R\033[0m)" << endl;
        cout << "    \033[38;5;203m➺\033[0m ";
        cout << "Place the tile (" << currentPlayer->getColor() <<"P\033[0m)" << endl;
        cout << "    \033[38;5;203m➺\033[0m ";
        cout << "Discard tile and skip turn (" << currentPlayer->getColor() <<"Q\033[0m)" << endl << endl;

        cout << "   ꕥ Type your choice: " << endl;
        cout << "    \033[38;5;203m➺\033[0m ";
        cin >> playerChoice;
        playerChoice = toupper(playerChoice);
        cout << endl;

        switch (playerChoice) {
            case 'F': {
                cout << "Flipping the tile...";
                cout << endl << currentPlayer->getColor();
                this_thread::sleep_for(chrono::seconds(1));
                currentTile.flipTile();
                currentTile.displayTile();
                cout << "\033[0m" << endl;
                break;
            }

            case 'R': {
                char rotationChoice;
                cout << "Do you want to rotate it clockwise (" <<
                    currentPlayer->getColor() <<"C\033[0m) or anticlockwise (" << currentPlayer->getColor() <<"A\033[0m)?" << endl;
                cout << "   ꕥ Type your choice: " << endl;
                cout << "       \033[38;5;203m➺\033[0m ";
                cin >> rotationChoice;
                rotationChoice = toupper(rotationChoice);

                if (rotationChoice == 'C') {
                    cout << "Rotating clockwise..." << endl;
                    cout << endl << currentPlayer->getColor();
                    this_thread::sleep_for(chrono::seconds(1));
                    currentTile.rotateTileClockwise();
                } else if (rotationChoice == 'A') {
                    cout << "Rotating anticlockwise..." << endl;
                    cout << endl << currentPlayer->getColor();
                    this_thread::sleep_for(chrono::seconds(1));
                    currentTile.rotateTileAntiClockwise();
                } else {
                    cout << endl << "033[31m ⚠︎ Invalid rotation choice! Please choose C or A.\033[0m" << endl;
                    break;
                }
                currentTile.displayTile();
                cout << "\033[0m" << endl;
                break;
            }

            case 'P': {
                if (currentTile.canBePlayed(board.getBoard(), currentPlayer->getNbr(), currentPlayer->getColor())) {
                    board.displayBoard();
                    currentTile.placeTile(board.getBoard(), *currentPlayer, currentRound);
                    tilePlaced = true;
                    cout << "Tile placed successfully!" << endl;

                    // Vérifie la capture du bonus
                    for (int i = 1; i < board.getBoard().size() - 1; i++) {
                        for (int j = 1; j < board.getBoard()[i].size() - 1; j++) {
                            if ((board.getBoard()[i][j].getCurrentSquare() == "E" ||
                                 board.getBoard()[i][j].getCurrentSquare() == "S" ||
                                 board.getBoard()[i][j].getCurrentSquare() == "R") &&
                                board.getBoard()[i-1][j].getPlayerNbr() == currentPlayer->getNbr() &&
                                board.getBoard()[i+1][j].getPlayerNbr() == currentPlayer->getNbr() &&
                                board.getBoard()[i][j-1].getPlayerNbr() == currentPlayer->getNbr() &&
                                board.getBoard()[i][j+1].getPlayerNbr() == currentPlayer->getNbr()) {

                                cout << "Bonus captured! Type: " << board.getBoard()[i][j].getCurrentSquare() << endl;

                                if (board.getBoard()[i][j].getCurrentSquare() == "S") {
                                    cout << "You can place a stone! ■" << endl;
                                    board.placeStoneSquare();
                                } else if (board.getBoard()[i][j].getCurrentSquare() == "E") {
                                    cout << "You received an exchange coupon! 🎟" << endl;
                                    currentPlayer->setNbrCoupons(currentPlayer->getNbrCoupons() + 1);
                                } else if (board.getBoard()[i][j].getCurrentSquare() == "R") {
                                    cout << "You can steal a tile! ⛏" << endl;
                                    board.useRobberySquare(*currentPlayer);
                                }
                                board.getBoard()[i][j].changeCurrentSquareColor(currentPlayer->getColor());
                            }
                        }
                    }

                } else {
                    cout << endl << "033[31m ⚠︎ This cannot be placed anywhere. Try another action!\033[0m" << endl;
                }
                break;
            }

            case 'Q': {
                cout << endl << "Tile discarded. Skipping turn." << endl << endl;
                this_thread::sleep_for(chrono::seconds(1));
                tilesList.pop_front();
                return;
            }

            default: {
                cout << endl << "\033[31m ⚠︎ Invalid choice! Please choose F, R, P, or Q.\033[0m" << endl;
                break;
            }
        }
    }
    tilesList.pop_front();
}

void Game::exchangeCouponMenu(Player* currentPlayer, Board& board, bool& exchangeCouponUsed) {
    cout << endl;
    cout << "=== EXCHANGE COUPON MENU" << currentPlayer->getColor() << " 🎟\033[0m ===" << endl << endl;
    cout << "What do you want to use your coupon for?" << endl;
    cout << "    \033[38;5;203m➺\033[0m ";
    cout << "Exchange tile? (" << currentPlayer->getColor() <<"E\033[0m)" << endl;
    cout << "    \033[38;5;203m➺\033[0m ";
    cout << "Break a stone square? (" << currentPlayer->getColor() <<"S\033[0m)" << endl << endl;

    char playerChoice;
    cout << "   ꕥ Type your choice: " << endl;
    cout << "       \033[38;5;203m➺\033[0m ";
    cin >> playerChoice;
    playerChoice = toupper(playerChoice);
    cout << endl;

    switch (playerChoice) {
        case 'E': {
            cout << "Choose a tile from the next 5 tiles:" << endl << endl;

            // Récupérer les 5 prochaines tiles
            vector<Tile> nextTiles;
            auto displayT = tilesList.begin();
            displayT++; // Commence à partir du 2ème

            int count = 0;
            while (displayT != tilesList.end() && count < 5) {
                nextTiles.push_back(*displayT);
                displayT++;
                count++;
            }

            // Afficher les tiles horizontalement
            if (!nextTiles.empty()) {
                cout << "───────────── Next Tiles ─────────────" << endl;

                vector<vector<string>> allTiles;
                for (auto &tile : nextTiles) {
                    string tileStr = tile.toString();
                    vector<string> lines;
                    stringstream ss(tileStr);
                    string line;

                    while (getline(ss, line)) {
                        if (!line.empty()) {
                            lines.push_back(line);
                        }
                    }
                    allTiles.push_back(lines);
                }

                // Afficher par lignes
                for (int lineNum = 0; lineNum < 6; lineNum++) {
                    for (int tileNum = 0; tileNum < allTiles.size(); tileNum++) {
                        if (lineNum < allTiles[tileNum].size()) {
                            cout << allTiles[tileNum][lineNum];
                        } else {
                            if (!allTiles[tileNum].empty()) {
                                cout << string(allTiles[tileNum][0].size(), ' ');
                            }
                        }
                        // Espace entre les tiles
                        if (tileNum < allTiles.size() - 1) {
                            cout << "    ";
                        }
                    }
                    cout << endl;
                }
                cout << endl;
            }

            // Demande le choix
            int chosenTileNbr;
            cout << endl << "   ꕥ Enter the tile number you want (1-5):" << endl;
            cout << "    \033[38;5;203m➺\033[0m ";
            cin >> chosenTileNbr;

            // Validation
            if (chosenTileNbr < 1 || chosenTileNbr > 5 || chosenTileNbr >= tilesList.size()) {
                cout << "\033[31m ⚠︎ Invalid tile number!︎\033[0m" << endl;
                return;
            }

            // Trouve la tile choisie
            auto chosenT = tilesList.begin();
            for (int i = 0; i < chosenTileNbr; i++) {
                chosenT++;
            }
            Tile chosenTile = *chosenT;

            // Déplace les tiles précédentes à la fin
            auto moveStart = tilesList.begin();
            auto moveEnd = chosenT;

            // Crée une liste temporaire avec les tiles à déplacer
            list<Tile> tilesToMove(moveStart, moveEnd);

            // Supprime les tiles déplacées du début
            tilesList.erase(moveStart, moveEnd);

            // Supprime la tile choisie de sa position actuelle
            tilesList.erase(chosenT);

            // La tile choisie devient la première
            tilesList.push_front(chosenTile);

            // Les tiles précédentes vont à la fin
            tilesList.splice(tilesList.end(), tilesToMove);

            exchangeCouponUsed = true;
            int newNbrCoupons = currentPlayer->getNbrCoupons();
            currentPlayer->setNbrCoupons(newNbrCoupons -= 1);

            cout << endl <<  "Tile exchanged successfully! Your new tile:" << endl << currentPlayer->getColor();
            tilesList.front().displayTile();
            cout << "\033[0m" << endl;
            break;
        }
        case 'S': {
            cout << "Which stone do you want to break? ⛏" << endl;

            char xChar;
            int x;
            int y;
            bool validStone = false;

            while (!validStone) {
                // Choix ligne
                do {
                    cout << "   Choose a line (type '0' to cancel):" << endl;
                    cout << "       \033[38;5;203m➺\033[0m ";
                    cin >> xChar;
                    xChar = toupper(xChar);

                    if (xChar == '0') {
                        cout << "Cancelling..." << endl;
                        return;
                    }

                } while (!isalpha(xChar) || xChar < 'A' || int(xChar) >= board.getBoard().size() + 65);

                x = int(xChar) - 65;

                // Choix colonne
                do {
                    cout << "   Choose a column (type '0' to cancel):" << endl;
                    cout << "       \033[38;5;203m➺\033[0m ";
                    cin >> y;

                    if (y == 0) {
                        cout << "Cancelling..." << endl;
                        return;
                    }

                    cin.clear();
                    cin.ignore();
                } while (cin.fail() || y < 1 || y > board.getBoard().size());

                y -= 1;

                // Vérification
                if (board.getBoard()[x][y].getCurrentSquare() != board.getBoard()[x][y].getStonedSquare()) {
                    cout << "\033[31m ⚠︎ This is not a stone!!\033[0m" << endl;
                    cout << "Please choose another one or type '0' to cancel." << endl;
                } else {
                    validStone = true;
                }
            }

            // Retirer la stone
            board.getBoard()[x][y].changeCurrentSquareToEmptySquare();

            exchangeCouponUsed = true;
            int newNbrCoupons = currentPlayer->getNbrCoupons();
            currentPlayer->setNbrCoupons(newNbrCoupons - 1);
            cout << "Stone removed!" << endl;
            break;
        }
    }
}