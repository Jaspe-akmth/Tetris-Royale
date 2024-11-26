#include "game.hpp"
using namespace std;

int Game::countId = 0;

Game::Game(): gameId(countId++), maxPlayers(0){};

Game::Game(Player host, int maxPlayers):gameId(countId++), maxPlayers(maxPlayers){
    players.push_back(host);
    state = "matchmaking";
    createGrid();
    addListPiece();
};

void Game::startParty(){
    state = "ongoing";
};

void Game::createGrid(){
    grid = Grid();
};

void Game::addListPiece(){
    int min = static_cast<int>(TetriminoType::I);
    int max = static_cast<int>(TetriminoType::J);

    // Generate random value and cast to TetriminoType
    for(int i = 0; i < 100; ++i){
        int randomValue = min + (rand() % (max - min + 1));
        listPiece.push_back(static_cast<TetriminoType>(randomValue);)
    }
};

Player Game::getPlayer(int playerIndex) const{
    return players[playerIndex];
}

void Game::addPlayer(Player player){
    if(players.size() < maxPlayers)
        players.push_back(player);
}

void Game::displayGrid(WINDOW* window) const{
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

