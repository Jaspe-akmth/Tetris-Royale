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
        enum stateType{
            ONGOING,
            GAME_OVER,
            MATCHMAKING
        };
        int targetedPlayerSpell;
        int malusNumber;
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
        struct Player{
            int score = 0;
            int combo = 0;
        };
        Player player;
    public:
         //Should be private but problem with a struct
        Game();
        ~Game();
        void startParty();
        void generateNewTetrimino();
        void userAction(int input);
        void insertTetriminos();
        virtual void refreshGrid();
        void refreshGrid_();
        virtual void tetriminosLanding();
        virtual int getMalusNumber(){return malusNumber;}
        virtual void setMalusNumber(int newMalusNumber){return;}
        void setTargetedPlayerSpell(int newTargetedPlayerSpell){targetedPlayerSpell = newTargetedPlayerSpell;}
        int getTargetedPlayerSpell(){return targetedPlayerSpell;}
        //virtual void computingScore(int numberLinesBreak);
        virtual void executeBonus(){return;}
        virtual void executeBonus(Game& game){return;}
        virtual void executeMalus(){return;}
        virtual void executeMalus(Game& game){return;}
        virtual void executeMalus(Grid& grid, int malusNumber){return;}
        Player& getPlayer();
        size_t getSizeListPiece();
        Grid& getGrid();
        stateType getState();
        Tetriminos getTetriminos();
        void setTetriminos(const Tetriminos& newTetriminos);
        float getSpeed() const;
        void setState(const stateType newState);
        void setSpeed(float amount);
        int getCombo(){return player.combo;}
        void setCombo(int newCombo){player.combo = newCombo;}
        int getScore(){return player.score;}
        void setScore(int newScore){player.score = newScore;}
};
