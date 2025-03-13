#pragma once
#include "game.hpp"
// #include "../server/server.hpp"
#include <SFML/Network.hpp>

class ClassicGame: public Game{
    public:
        void giveToServer(std::vector<std::vector<Cell>> grid, int countClearLines);
        void receive(int idClient, std::string);
        void tetriminosLanding() override;
        void computingScore(int numberLinesBreak, int playerIndex);
        void receiveMalus(int malusNumber);
};