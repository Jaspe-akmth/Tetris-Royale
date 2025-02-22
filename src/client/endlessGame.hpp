#pragma once

#include "game.hpp"

class EndlessGame: public Game{
    public:
        EndlessGame();
        ~EndlessGame();

        void addLB(int score);
        void computingScore(int numberLinesBreak, int playerIndex);
        void tetriminosLanding() override;
        void refreshGrid() override;
        void updateGridAndBroadcast(std::string grid, int linesBreak);
};