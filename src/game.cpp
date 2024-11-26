#include "game.hpp"
#include <string>
using namespace std;

int Game::countId = 0;

Game::Game(): gameId(countId++), maxPlayers(0), tetriminos(Tetriminos()){
    addListPiece();
};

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
    // int min = static_cast<int>(TetriminoType::I);
    // int max = static_cast<int>(TetriminoType::J);

    // // Generate random value and cast to TetriminoType
    // for(int i = 0; i < 100; ++i){
    //     int randomValue = min + (rand() % (max - min + 1));
    //     listPiece.push_back(static_cast<TetriminoType>(randomValue));
    // }
    listPiece.push_back(TetriminoType::T);
};

Player Game::getPlayer(int playerIndex) const{
    return players[playerIndex];
}

void Game::addPlayer(Player player){
    if(players.size() < maxPlayers)
        players.push_back(player);
}

void Game::displayGrid(WINDOW* window) {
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
    if(tetriminos.getForm()[0] == Point(-1, -1)){
        mvaddstr(29, 0, std::to_string(listPiece.size()).c_str()); // TEST
        mvaddstr(29, 0, std::to_string(static_cast<int>(listPiece[0])).c_str()); // TEST        
        if(listPiece.size() > 0){
            tetriminos = Tetriminos(listPiece.back(), Point(grid.getWidth()/2, 4));
            listPiece.pop_back();
            grid.insertTetriminos(tetriminos);
        }
    }

    mvaddstr(30, 0, std::to_string(tetriminos.getPosition().x).c_str());
    mvaddstr(30, 5, std::to_string(tetriminos.getPosition().y).c_str());
    grid.dropPiece(tetriminos.getForm());
}
void Game::endgame(){};

void Game::userAction(char input){
    switch(input){
        case 'r':
            tetriminos.rotate();
            break;
    }
}
Game::~Game(){};

