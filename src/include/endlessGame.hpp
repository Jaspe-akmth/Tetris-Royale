#pragma once

#include "SFML/Network.hpp"
#include "game.hpp"

class EndlessGame: public Game{
    public:
        EndlessGame();
        ~EndlessGame();
        void computingScore(int numberLinesBreak);
        void tetriminosLanding();
        void refreshGrid() override;
};