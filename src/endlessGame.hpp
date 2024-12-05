#pragma once
#include "game.hpp"

class EndlessGame: public Game{
    private:
        int speed = 1;
    public:
        EndlessGame();

        void setSpeed(int amount);

        void addLB(int score);

        void computingScore(int numberLinesBreak, int playerIndex);

        void tetriminosLanding() override;

        ~EndlessGame();
};