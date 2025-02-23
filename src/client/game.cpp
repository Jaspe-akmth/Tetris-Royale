#include "game.hpp"

int Game::countId = 0;

void Game::checkEndGame(){
    if (tetriminos.isValid()){
        return;
    } 
    Tetriminos newTetriminos = Tetriminos(listPiece.back(), Point(grid.getWidth()/2, 4));
    for (Point& elem: newTetriminos.getForm()){
        if (grid[elem.y][elem.x].getIsPiece()){
            setState("Game Over");
            return;
        }
    }
}

Game::Game(sf::TcpSocket& clientSocket):gameId(countId++), tetriminos(Tetriminos()), maxPlayers(1), clientSocket(clientSocket){
    generateNewTetrimino();
    addPlayer(Player());
};

Game::Game(Player host, int maxPlayers, sf::TcpSocket& clientSocket):gameId(countId++), tetriminos(Tetriminos()), maxPlayers(maxPlayers), clientSocket(clientSocket){
    players.push_back(host);
    state = "matchmaking";
    createGrid();
    generateNewTetrimino();

};

void Game::startParty(){
    state = "ongoing";
};

void Game::createGrid(){
    grid = Grid();
};

void Game::generateNewTetrimino(){
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    int min = static_cast<int>(TetriminoType::I);
    int max = static_cast<int>(TetriminoType::J);

    int randomValue = min + (rand() % (max - min + 1));
    TetriminoType newType = static_cast<TetriminoType>(randomValue);
    tetriminos = Tetriminos(newType, Point(grid.getWidth()/2, 2));
    listPiece.push_back(newType);
    grid.setIsPiece(tetriminos.getForm(), true, tetriminos.getColor());

};

size_t Game::getSizeListPiece(){
    return listPiece.size();
}

Player& Game::getPlayer(int playerIndex){
    return players[playerIndex];
}

std::vector<Player> Game:: getPlayers() const{
    return players;
}

void Game::addPlayer(Player player){
    if(players.size() < maxPlayers)
        players.push_back(player);
}

Grid Game::getGrid() const{
    return grid;
}


void Game::insertTetriminos(){
    if(!tetriminos.isValid()){
        generateNewTetrimino();
    }
}

void Game::refreshGrid(){
    auto currentTime = std::chrono::steady_clock::now(); 
    if(std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastTime).count() >= speed){
        _refreshGrid();
        lastTime = currentTime;
    }
}

void Game::_refreshGrid(){
    insertTetriminos();
    if(grid.checkYMove(tetriminos.getForm())){
        grid.setIsPiece(tetriminos.getForm(), false);
        grid.dropPiece(tetriminos.getForm());//TODO 
        players[0].addScore(1);
    }
    else{
        tetriminosLanding();
    }
    checkEndGame();

}

void Game::tetriminosLanding(){
    grid.setIsPiece(tetriminos.getForm(), true, tetriminos.getColor());
    tetriminos.setInvalid();
}

void Game::setState(const std::string& newState){
    state = newState;
}

std::string Game::getState(){return state;}

void Game::userAction(int input){
    insertTetriminos();
    grid.setIsPiece(tetriminos.getForm(), false);
    switch(input){
        case 'j':
        case 'z': {
            bool clockwise = false; // 'z' tourne dans le sens antihoraire
            Tetriminos temp = tetriminos.rotate(clockwise);
            grid.correctXMove(temp.getForm());
            if(grid.checkYMove(temp.getForm())){
                tetriminos = temp;
            }
            break;
        }
        case 'w': {
            bool clockwise = true; // 'w' tourne dans le sens horaire
            Tetriminos temp = tetriminos.rotate(clockwise);
            grid.correctXMove(temp.getForm());
            if(grid.checkYMove(temp.getForm())){
                tetriminos = temp;
            }
            break;
        }
        case 'a':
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
            _refreshGrid();
            lastTime = std::chrono::steady_clock::now();
            return;
        case '\n':
        case ' ':
            while(grid.checkYMove(tetriminos.getForm())){
                grid.dropPiece(tetriminos.getForm());
                players[0].addScore(1);
            }
            tetriminosLanding();
            checkEndGame();
            lastTime = std::chrono::steady_clock::now();
            return;
    }

    grid.setIsPiece(tetriminos.getForm(), true, tetriminos.getColor());
} 

Tetriminos Game::getTetriminos(){return tetriminos;}

Game::~Game(){};

void Game::setSpeed(float amount){
    speed = amount;
};
float Game::getSpeed() const{
    return speed;
}
