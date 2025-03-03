#pragma once

#include <vector>
#include <string>
#include <random>
#include <chrono>

#include "ncursesw/cursesw.h"
#include <SFML/Network.hpp>
#include <locale.h>

#include "player.hpp"
#include "grid.hpp"
struct Player {
    int combo;
    int score;
};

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
        Player player;
    
    protected:
        unsigned int maxPlayers;
        Grid grid;
        sf::TcpSocket& clientSocket;
    
    public:
        Game();
        Game(sf::TcpSocket& clientSocket);
        Game(Player host, int maxPlayers, sf::TcpSocket& clientSocket);
        ~Game();

        void startParty();
        void createGrid(); // Should return Grid or not ?? TODO
        void generateNewTetrimino();
        void addPlayer(Player player);
        void userAction(int input);
        void insertTetriminos();
        virtual void refreshGrid();
        void refreshGrid_();
        virtual void tetriminosLanding();
        void computingScore(int numberLinesBreak);
        
        size_t getSizeListPiece();
        Player& getPlayer(int playerIndex);
        std::vector<Player> getPlayers() const;
        Grid getGrid() const;
        std::string getState();
        Tetriminos getTetriminos();
        void setTetriminos(const Tetriminos& newTetriminos);
        float getSpeed() const;

        void setState(const std::string& newState);
        void setSpeed(float amount);
};
