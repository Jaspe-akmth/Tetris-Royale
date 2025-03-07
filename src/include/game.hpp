#pragma once

#include <vector>
#include <string>
#include <random>
#include <chrono>

#include "ncursesw/cursesw.h"
#include <SFML/Network.hpp>
#include <locale.h>

//#include "player.hpp"
#include "grid.hpp"

class Game{
    private:
		struct Player{
			int score = 0;
			int combo = 0;
		};
        enum stateType{
            ONGOING,
            GAME_OVER,
            MATCHMAKING
        };
		Player player;
        static int countId;
        int gameId;
        float speed = 1.5;
        std::chrono::time_point<std::chrono::steady_clock> lastTime = std::chrono::steady_clock::now();
        stateType state; 
        std::vector<TetriminoType> listPiece;
        Tetriminos tetriminos;
        void checkEndGame();
    
    protected:
        Grid grid;
    
    public:
        Game();
        ~Game();
        void startParty();
        void generateNewTetrimino();
        void userAction(int input);
        void insertTetriminos();
        virtual void refreshGrid();
        void refreshGrid_();
        virtual void tetriminosLanding();
        
        size_t getSizeListPiece();
        Grid getGrid() const;
        stateType getState();
        Tetriminos getTetriminos();
        float getSpeed() const;
		Player getPlayer() const;
        void setState(const stateType newState);
        void setSpeed(float amount);
};
