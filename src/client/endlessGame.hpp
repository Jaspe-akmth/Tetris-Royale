#pragma once

#include "SFML/Network.hpp"
#include "game.hpp"

class EndlessGame: public Game{
    public:
        EndlessGame(sf::TcpSocket& clientSocket);
        ~EndlessGame();

        void addLB(int score);
        void computingScore(int numberLinesBreak, int playerIndex);
        void tetriminosLanding() override;
        void refreshGrid() override;
        //à éliminer lorsque le texte client/serveur sera concluant
        void updateGridAndBroadcast(std::string grid, int linesBreak);
        void giveToServer(std::vector<std::vector<Cell>> grid, int countClearLines);
};