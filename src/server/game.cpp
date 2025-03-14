#include "../include/game.hpp"

int Game::countId = 0;


bool Game::checkEndGame(){
    if (tetriminos.isValid()){
        return false;
    }
	generateNewTetrimino();
    for (Point& elem: tetriminos.getForm()){
        if (grid[elem.y][elem.x].getIsPiece()){
            setState(1); //Should be GAME_OVER
            return true;
        }
    }
	return false;
}

Game::Game(): gameId(countId++), state(ONGOING), tetriminos(Tetriminos()), grid(Grid()), player(Player()){  
    generateNewTetrimino();
	insertTetriminos();
};

void Game::startParty(){
    state = ONGOING;
};

void Game::generateNewTetrimino(){
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    int min = static_cast<int>(TetriminoType::I);
    int max = static_cast<int>(TetriminoType::J);
    int randomValue = min + (rand() % (max - min + 1));
    TetriminoType newType = static_cast<TetriminoType>(randomValue);
    setTetriminos(Tetriminos(newType, Point(grid.getWidth()/2, 2)));

	speedCounter++;
};

Grid& Game::getGrid(){
    return grid;
}


void Game::insertTetriminos(){
    grid.setIsPiece(tetriminos.getForm(), true, tetriminos.getColor());
}

void Game::refreshGrid(){
    auto currentTime = std::chrono::steady_clock::now(); 
    if(std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastTime).count() >= speed){
        refreshGrid_();
        lastTime = currentTime;
    }
}

void Game::refreshGrid_(){
	if(!checkEndGame()){
    	insertTetriminos();
	}
	if(speedCounter % 10){
		setSpeed(getSpeed() * 0.55);
	}
    if(grid.checkYMove(tetriminos.getForm())){
        grid.setIsPiece(tetriminos.getForm(), false);
        grid.dropPiece(tetriminos.getForm());
    }
    else{
        tetriminosLanding();
    }
}

void Game::tetriminosLanding(){
    grid.setIsPiece(tetriminos.getForm(), true, tetriminos.getColor());
    tetriminos.setInvalid();
    int countClearLines = grid.clearLine();
    computingScore(countClearLines);
    setClearedLines(countClearLines);
}

void Game::setState(int newState){
    if (newState == 0){
        state = stateType::ONGOING;
    }
    else if (newState == 1){
        state = stateType::GAME_OVER;
    }
    else{
        state = stateType::MATCHMAKING;
    }
}

Game::stateType Game::getState(){return state;}

void Game::userAction(int input){
	if(!checkEndGame()){
    	insertTetriminos();
	}
	grid.setIsPiece(tetriminos.getForm(), false);
	switch(input){
		case 'j':
		case 'z':
		case 'k':
		case 'w': 
			{
				bool clockwise = (input == 'k' || input == 'w');
				Tetriminos temp = tetriminos.rotate(clockwise);
				grid.correctXMove(temp.getForm());
				if(grid.checkYMove(temp.getForm())){
					tetriminos = temp;
				}
				break;
			}
		case 'a':
		case 'q':
		case 'd': 
			{
				int direction = (input == 'd')?1:-1;
				if(grid.checkXMove(tetriminos.getForm(), direction))
					for(Point& elem:tetriminos.getForm())
						elem.x += direction;
				grid.correctXMove(tetriminos.getForm());
				break;
			}
		case 's':
			refreshGrid_();
			lastTime = std::chrono::steady_clock::now();
			return;
		case '\n':
		case ' ':
			while(grid.checkYMove(tetriminos.getForm())){
				grid.dropPiece(tetriminos.getForm());
			}
			tetriminosLanding();
			checkEndGame();
			lastTime = std::chrono::steady_clock::now();
			return;
		case '.':
        default:
			refreshGrid();
            break;
	}
	if(tetriminos.isValid()){
		grid.setIsPiece(tetriminos.getForm(), true, tetriminos.getColor());
    }
} 

Tetriminos Game::getTetriminos(){return tetriminos;}

void Game::setTetriminos(const Tetriminos& newTetriminos) {
    tetriminos = newTetriminos;
}

Game::~Game(){};

void Game::setSpeed(float amount){
    speed = amount;
};
float Game::getSpeed() const{
    return speed;
}

Game::Player& Game::getPlayer() {return player;}

void Game::computingScore(int numberLinesBreak){
    switch (numberLinesBreak){
        case 1:
            setCombo(getCombo() + 1);
            setScore(40 * getCombo() + 1);
            break;
        case 2:
            setCombo(getCombo() + 2);
            setScore(getScore() + 100 * getCombo() + 1);
            break;
        case 3:
            setCombo(getCombo() + 3); 
            setScore(getScore() + 300* getCombo() + 1);
            break;
        case 4:
            setCombo(getCombo() + 4);
            setScore(getScore() + 1200 * getCombo() + 1);
            break;
        default:
            setCombo(0);
            setScore(getScore() + 1); // For the landing of a Tertiminos 
            break;
    }

}

