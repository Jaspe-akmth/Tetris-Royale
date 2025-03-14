#pragma once

#include <vector>
#include <string>
#include <random>
#include <chrono>

#include "ncursesw/cursesw.h"
#include <SFML/Network.hpp>
#include <locale.h>

#include "grid.hpp"

#include "gameConst.hpp"

class Game{
    private:
        enum stateType{
            ONGOING,
            GAME_OVER,
            MATCHMAKING
        };
        static int countId;
        int gameId;
        stateType state;
        float speed = 1.5;
        std::chrono::time_point<std::chrono::steady_clock> lastTime = std::chrono::steady_clock::now();
        Tetriminos tetriminos;
        bool checkEndGame();
        Grid grid;
		int speedCounter = 0;
		
		//Shouldn't be there -> sol: same as executePOwer();
		int malusNumber = 0;
        int targetedPlayerSpell = 0;

    protected:
        struct Player{
            int score = 0;
            int combo = 0;
        };
        //Should be private but problem with a struct
        Player player;
    public:
        Game();
        ~Game();
        void startParty();
        virtual void userAction(int input);
        void insertTetriminos();
        virtual void generateNewTetrimino();
        virtual void tetriminosLanding();
        virtual void computingScore(int numberLinesBreak);
        virtual void refreshGrid();
		void refreshGrid_();
		//Shouldn't be there -> sol: std::declval<Power>() (see Chatgpt) need more info
		virtual void executePower(Power type, int malusNumber){} 

		//Getter
        Player& getPlayer();
        Grid& getGrid();
        stateType getState();
        Tetriminos getTetriminos();
        float getSpeed() const;
        int getCombo(){return player.combo;}
        int getScore(){return player.score;}
        int getTargetedPlayerSpell(){return targetedPlayerSpell;}
        int getMalusNumber(){return malusNumber;}
		//Setter
        void setState(int newState);
		void setTetriminos(const Tetriminos& newTetriminos);
        void setSpeed(float amount);
        void setCombo(int newCombo){player.combo = newCombo;}
        void setScore(int newScore){player.score = newScore;}
        void setTargetedPlayerSpell(int newTargetedPlayerSpell){targetedPlayerSpell = newTargetedPlayerSpell;}
        void setMalusNumber(int newMalusNumber){malusNumber = newMalusNumber;}
};
