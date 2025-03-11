#pragma once
#include "game.hpp"
// #include "../server/server.hpp"
#include <SFML/Network.hpp>
#include <typeinfo>

class ClassicGame: public Game{
    int malusNumber = 0;
    public:
        void executeMalus(Grid& gridTargetedPlayerSpell, int malusNumber);
        void tetriminosLanding() override;
        void computingScore(int numberLinesBreak);
        int getMalusNumber(){return malusNumber;}
        void setMalusNumber(int newMalusNumber){malusNumber = newMalusNumber;}
};