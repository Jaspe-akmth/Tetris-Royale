#pragma once
#include "player.hpp"
#include "grid.hpp"

#include "ncursesw/cursesw.h"
#include <locale.h>

#include <vector>
#include <string>
#include <random>
#include <chrono>

class Game{
    private:
        static int countId;
        int gameId;
        std::vector<Player> players;
        std::vector<Player> watchers;
        std::string state; //Could be a char check if possible TODO
        Grid grid;
        std::vector<TetriminoType> listPiece;
        Tetriminos tetriminos;
        void checkEndGame();
    
    protected:
        long unsigned int maxPlayers;
    
    public:
        Game();

        Game(Player host, int maxPlayers);

        void startParty();
        void createGrid(); // Should return Grid or not ?? TODO
        void addListPiece();
        size_t getSizeListPiece();
        Player getPlayer(int playerIndex) const;
        std::vector<Player> getPlayers() const;
        void addPlayer(Player player);
        Grid getGrid() const;
        void insertTetriminos();
        void refreshGrid();
        void tetriminosLanding();
        std::string getState();
        void setState(std::string newState);
        void userAction(int input);
        Tetriminos getTetriminos();
        ~Game();
};
