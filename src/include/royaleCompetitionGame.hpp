#pragma once
#include "game.hpp"
#include "classicGame.hpp"
#include <SFML/Network.hpp>



class RoyalCompetitionGame: public ClassicGame{
    public:
        RoyalCompetitionGame();
        void invertControlsForNextBlocks( int numberOfBlocks = 3);
        void blockControlsForNextBlocks( int numberOfBlocks = 1);
        void handleInput( int input);
};