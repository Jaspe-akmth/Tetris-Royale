#include "game.hpp"
using namespace std;

int Game::countId = 0;

Game::Game(): gameId(countId++), maxPlayers(0){};

Game::Game(Player host, int maxPlayers):gameId(countId++), maxPlayers(maxPlayers){
    players.push_back(host);
    state = "matchmaking";
    createGrid();
};

void Game::startParty(){
    state = "ongoing";
};

void Game::createGrid(){
    grid = Grid();
};

Player Game::getPlayer(int playerIndex){
    return players[playerIndex];
}

void Game::addPlayer(Player player){
    if(players.size() < maxPlayers)
        players.push_back(player);
}

void Game::displayGrid(WINDOW* window){
    refreshGrid();
    
    for(int y=0; y< grid.getHeight(); y++){
        for(int x=0; x < grid.getWidth(); x++){
            if(grid.getGrid()[y][x].getIsPiece())
                mvwaddwstr(window, y, x, L"█");
            else 
                mvwaddstr(window, y, x, " ");
        }
    }
}

void Game::refreshGrid(){
    // Tetriminos tetriminos = listPiece.back();
    // listPiece.pop_back();
    grid.dropPiece();
    // grid.add

}

Game::~Game(){};

