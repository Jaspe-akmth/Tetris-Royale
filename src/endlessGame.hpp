#pragma once
#include "game.hpp"

class EndlessGame: public Game{
    private:
        float speed = 1.5;
    public:
        EndlessGame();

        void setSpeed(float amount);

        void addLB(int score);

        void computingScore(int numberLinesBreak, int playerIndex);

        void tetriminosLanding() override;

        float getSpeed() const ;

        ~EndlessGame();
};