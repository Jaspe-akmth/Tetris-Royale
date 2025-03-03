#pragma once
#include "game.hpp"
// #include "../server/server.hpp"
#include <SFML/Network.hpp>

class ClassicGame: public Game{
    public:
<<<<<<< HEAD
        void tetriminosLanding() override; //envoi malus
        void computingScore(int numberLinesBreak, int playerIndex); // mettre dans game. enleve endless et classic
        void receiveMalus(); 
=======
        void giveToServer(std::vector<std::vector<Cell>> grid, int countClearLines);
        void receive(int idClient, std::string);
        void tetriminosLanding() override;
        void computingScore(int numberLinesBreak, int playerIndex);

>>>>>>> main
};