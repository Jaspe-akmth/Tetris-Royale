#pragma once
#include "game.hpp"
#include <SFML/Network.hpp>
#include <typeinfo>

class ClassicGame: public Game{
    int malusNumber = 0;
    public:
        void executePower(Power type) override;
        void tetriminosLanding() override;
        void computingScore(int numberLinesBreak) override;
        int getMalusNumber(){return malusNumber;}
        void setMalusNumber(int newMalusNumber){malusNumber = newMalusNumber;}
};
