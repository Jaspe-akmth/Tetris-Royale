#pragma once
#include "game.hpp"
#include <SFML/Network.hpp>
#include <typeinfo>

class ClassicGame: public Game{
    public:
        void executePower(Power type, int malusNumber) override;
        //void computingScore(int numberLinesBreak) override;
};
