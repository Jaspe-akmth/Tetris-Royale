#include "game.hpp"
using namespace std;

int Game::countId = 0;

void Game::checkEndGame(){
    if (tetriminos.isValid()){
        return;
    } 
    Tetriminos newTetriminos = Tetriminos(listPiece.back(), Point(grid.getWidth()/2, 4));
    for (Point& elem: newTetriminos.getForm()){
        if (grid.getGrid()[elem.y][elem.x].getIsPiece()){
            setState("Game Over");
            return;
        }
    }
}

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
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    int min = static_cast<int>(TetriminoType::I);
    int max = static_cast<int>(TetriminoType::J);

    // Generate random value and cast to TetriminoType
    for(int i = 0; i < 1999; ++i){
        int randomValue = min + (rand() % (max - min + 1));
        listPiece.push_back(static_cast<TetriminoType>(randomValue));
    }
};

size_t Game::getSizeListPiece(){
    return listPiece.size();
}

Player Game::getPlayer(int playerIndex) const{
    return players[playerIndex];
}

void Game::addPlayer(Player player){
    if(players.size() < maxPlayers)
        players.push_back(player);
}

void Game::displayGrid(WINDOW* window) {    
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
    if(!tetriminos.isValid()){
        if(listPiece.size() > 0){
            tetriminos = Tetriminos(listPiece.back(), Point(grid.getWidth()/2, 4));
            listPiece.pop_back();
            grid.insertTetriminos(tetriminos);
            return;
        }
    }
    
    if(grid.checkYMove(tetriminos.getForm()))
        grid.dropPiece(tetriminos.getForm());//TODO 
    else{
        tetriminos.setInvalid();
        grid.clearLine();
    }
    checkEndGame();
}

void Game::setState(std::string newState){
    state = newState;
}

std::string Game::getState(){return state;}

void Game::userAction(int input){
    if(!tetriminos.isValid()){
        tetriminos = Tetriminos(listPiece.back(), Point(grid.getWidth()/2, 4));
        listPiece.pop_back();
        grid.insertTetriminos(tetriminos);
        return;
    }

    for(Point& pos:tetriminos.getForm()){
        grid.getGrid()[pos.y][pos.x].setIsPiece(false);
    }

    switch(input){
        case 'j':
        case 'k':{
            bool clockwise = (input =='k');
            Tetriminos temp = tetriminos.rotate(clockwise);
            grid.correctXMove(temp.getForm());
            if(grid.checkYMove(temp.getForm())){
                tetriminos = temp;
                // grid.correctXMove(tetriminos.getForm());
            }
            break;
        }
        case 'q':
        case 'd':{
            int direction = (input == 'd')?1:-1;
            if(grid.checkXMove(tetriminos.getForm(), direction))
                for(Point& elem:tetriminos.getForm())
                    elem.x += direction;
            grid.correctXMove(tetriminos.getForm());
        break;
        }
        case 's':
            if(!tetriminos.isValid()) return;

            if(grid.checkYMove(tetriminos.getForm())){ 
                grid.dropPiece(tetriminos.getForm());
            }
            else{
                //redraw
                for(Point& pos:tetriminos.getForm()){
                    grid.getGrid()[pos.y][pos.x].setIsPiece(true);
                }
                tetriminos.setInvalid();
                grid.clearLine();
                return;
            }
            break;
        case '\n':
        case ' ':
            while(grid.checkYMove(tetriminos.getForm())){
                grid.dropPiece(tetriminos.getForm());
            }
            tetriminos.setInvalid();
            grid.clearLine();
            return;
    }
    // if(!tetriminos.isValid()) return;

    for(Point& pos:tetriminos.getForm()){
        grid.getGrid()[pos.y][pos.x].setIsPiece(true);
    }
} 

Tetriminos Game::getTetriminos(){return tetriminos;}

Game::~Game(){};

