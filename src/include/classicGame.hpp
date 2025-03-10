#pragma once
#include "game.hpp"
// #include "../server/server.hpp"
#include <SFML/Network.hpp>

class ClassicGame: public Game{
    public:
        void executeMalus();
        void tetriminosLanding() override;
        void computingScore(int numberLinesBreak, int playerIndex);

};