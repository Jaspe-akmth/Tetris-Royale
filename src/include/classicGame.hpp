#pragma once
#include "game.hpp"
// #include "../server/server.hpp"
#include <SFML/Network.hpp>

class ClassicGame: public Game{
    public:
        void tetriminosLanding() override; //envoi malus
        void computingScore(int numberLinesBreak, int playerIndex); // mettre dans game. enleve endless et classic
        void receiveMalus(); 
};