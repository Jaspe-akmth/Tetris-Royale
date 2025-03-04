#pragma once
#include "game.hpp"
// #include "../server/server.hpp"
#include <SFML/Network.hpp>

class ClassicGame: public Game{
    public:
        void tetriminosLanding() override; // Verifie si combo
        void receiveMalus(int malusNumber); // AJout de ligne malus

};