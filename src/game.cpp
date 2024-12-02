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

Game::Game(): gameId(countId++), tetriminos(Tetriminos()), maxPlayers(1){
    addListPiece();
    addPlayer(Player());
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

void Game::displayScore(WINDOW* window){
    int x = 0;
    int y = 22;
    for (Player player: players){
        mvwaddstr(window, y, x, "score: ");
        mvwaddstr(window, y++, x + 8, to_string(player.getScore()).c_str());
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
    
    if(grid.checkYMove(tetriminos.getForm())){
        grid.dropPiece(tetriminos.getForm());//TODO 
        players[0].addScore(1);
    }
    else{
        tetriminos.setInvalid();
        int countClearLines = grid.clearLine();
        players[0].addScore(countClearLines);
        players[0].addCombo();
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
                players[0].addScore(1);
            }
            else{
                //redraw
                for(Point& pos:tetriminos.getForm()){
                    grid.getGrid()[pos.y][pos.x].setIsPiece(true);
                }
                tetriminos.setInvalid();
                int countClearLines = grid.clearLine();
                players[0].addScore(countClearLines);
                players[0].addCombo();
                return;
            }
            break;
        case '\n':
        case ' ':
            while(grid.checkYMove(tetriminos.getForm())){
                grid.dropPiece(tetriminos.getForm());
                players[0].addScore(1);
            }
            for(Point& pos:tetriminos.getForm()){
                grid.getGrid()[pos.y][pos.x].setIsPiece(true); //TODO optimize
            }
            tetriminos.setInvalid();
            int countClearLines = grid.clearLine();
            players[0].addScore(countClearLines);
            players[0].addCombo();
            return;
    }
    // if(!tetriminos.isValid()) return;

    for(Point& pos:tetriminos.getForm()){
        grid.getGrid()[pos.y][pos.x].setIsPiece(true);
    }
} 

Tetriminos Game::getTetriminos(){return tetriminos;}

Game::~Game(){};

