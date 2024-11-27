#include "game.hpp"
using namespace std;

int Game::countId = 0;

Game::Game(): gameId(countId++), tetriminos(Tetriminos()), maxPlayers(0){
    addListPiece();
};

Game::Game(Player host, int maxPlayers):gameId(countId++), tetriminos(Tetriminos()), maxPlayers(maxPlayers){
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
        listPiece.push_back(static_cast<TetriminoType>(randomValue));
    }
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
                mvwaddwstr(window, y, x*2, L"██");
            else 
                mvwaddstr(window, y, x*2, "  ");
        }
    }
}

void Game::refreshGrid(){
    if(tetriminos.getForm()[0] == Point(-1, -1)){
        if(listPiece.size() > 0){
            tetriminos = Tetriminos(listPiece.back(), Point(grid.getWidth()/2, 4));
            listPiece.pop_back();
            grid.insertTetriminos(tetriminos);
        }
    }
    grid.dropPiece(tetriminos.getForm());
}
void Game::endgame(){};

void Game::userAction(char input){
    if(tetriminos.getForm()[0] == Point(-1, -1)) return;

    for(Point& pos:tetriminos.getForm()){
        grid.getGrid()[pos.y][pos.x].setIsPiece(false);
    }

    switch(input){
        case 'j':
        case 'k':{
            bool clockwise = (input =='k');

            if(grid.checkYMove(tetriminos.rotate(clockwise).getForm())){
                mvwaddstr(stdscr, 34, 0, "OUI");
                tetriminos = tetriminos.rotate(clockwise);
                grid.checkXMove(tetriminos.getForm());
            }else{mvwaddstr(stdscr, 34, 0, "NON");}
            break;
        }
        case 'q':
        case 'd':{
            int direction = (input == 'd')?1:-1;
            for(Point& elem:tetriminos.getForm())
                elem.x += direction;
            grid.checkXMove(tetriminos.getForm());
        break;
        }
    }

    for(Point& pos:tetriminos.getForm()){
        grid.getGrid()[pos.y][pos.x].setIsPiece(true);
    }
}
Game::~Game(){};

