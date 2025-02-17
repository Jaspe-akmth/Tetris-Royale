#pragma once
#include "game.hpp"
#include "../client src/server.hpp"

class ClassicGame: public Game{
    public:
        void give(std::vector<std::vector<Cell>> grid, int idPlayer, int countClearLines);
        void receive(int idClient, std::string )
        void tetriminosLanding() override;
        void computingScore(int numberLinesBreak, int playerIndex);

};