#pragma once
#include "player.hpp"
//#inclue "grid.hpp"

#include <vector>
#include <string>

class Game{
    private:
        static int countId;
        int gameId;
        std::vector<Player> players;
        std::vector<Player> watchers;
        std::string state; //Could be a char check if possible TODO
    
    protected:
        int maxPlayers;
    
    public:
        Game();

        Game(Player host, int maxPlayers);

        void startParty();
        void createGrid();// Should return Grid or not ?? TODO

        ~Game();
};

static int countId = 0;
