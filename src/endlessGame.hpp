#pragma once
#include "game.hpp"

class EndlessGame: public Game{
    private:
    public:
        EndlessGame();

        void addLB(int score);

        void computingScore(int numberLinesBreak, int playerIndex);

        void tetriminosLanding() override;

        void refreshGrid() override;
        
        ~EndlessGame();
};