#pragma once

#include <vector>
#include <string>
#include <random>
#include <chrono>

#include "ncursesw/cursesw.h"
#include <locale.h>

#include "player.hpp"
#include "grid.hpp"

class Game{
    private:
        static int countId;
        int gameId;
        float speed = 1.5;
        std::chrono::time_point<std::chrono::steady_clock> lastTime = std::chrono::steady_clock::now();
        std::vector<Player> players;
        std::vector<Player> watchers;
        std::string state; //Could be a char check if possible TODO
        std::vector<TetriminoType> listPiece;
        Tetriminos tetriminos;
        void checkEndGame();
    
    protected:
        unsigned int maxPlayers;
        Grid grid;
    
    public:
        Game();
        Game(Player host, int maxPlayers);
        ~Game();

        void startParty();
        void createGrid(); // Should return Grid or not ?? TODO
        void addListPiece();
        void addPlayer(Player player);
        void userAction(int input);
        void insertTetriminos();
        virtual void refreshGrid();
        void _refreshGrid();
        virtual void tetriminosLanding();
        
        size_t getSizeListPiece();
        Player& getPlayer(int playerIndex);
        std::vector<Player> getPlayers() const;
        Grid getGrid() const;
        std::string getState();
        Tetriminos getTetriminos();
        float getSpeed() const;

        void setState(const std::string& newState);
        void setSpeed(float amount);

};
