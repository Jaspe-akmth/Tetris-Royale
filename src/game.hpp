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

        void startParty();
        void createGrid(); // Should return Grid or not ?? TODO
        void addListPiece();
        size_t getSizeListPiece();
        Player& getPlayer(int playerIndex);
        std::vector<Player> getPlayers() const;
        void addPlayer(Player player);
        Grid getGrid() const;
        void insertTetriminos();
        virtual void refreshGrid();
        void _refreshGrid();
        virtual void tetriminosLanding();
        std::string getState();
        void setState(const std::string& newState);
        void userAction(int input);
        Tetriminos getTetriminos();
        ~Game();
        void setSpeed(float amount);
        float getSpeed() const;

};
