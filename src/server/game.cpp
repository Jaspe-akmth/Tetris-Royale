#include "../include/game.hpp"

int Game::countId = 0;


bool Game::checkEndGame(){
    if (tetriminos.isValid()){
        return false;
    }
    Logger::add("Client", "Youhou je suis ici");
	generateNewTetrimino();
    Logger::add("Client", "Youhou je viens de passer generateNewTetrimino");
    for (Point& elem: tetriminos.getForm()){
        Logger::add("Client", elem.y);
        Logger::add("Client", elem.x);
        if (grid[elem.y][elem.x].getIsPiece()){
            Logger::add("Client", "Game over");
            setState(1); //Should be GAME_OVER
            return true;
        }
    }
    Logger::add("Client", "J'ai passé checkEndGame()");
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
    Logger::add("Client", max);
    Logger::add("Client", min);
    int randomValue = min + (rand() % (max - min + 1));
    TetriminoType newType = static_cast<TetriminoType>(randomValue);
    setTetriminos(Tetriminos(newType, Point(grid.getWidth()/2, 2)));

};

Grid& Game::getGrid(){
    return grid;
}


void Game::insertTetriminos(){
    Logger::add("Client", "dans insertTetriminos");
    if (!tetriminos.isValid()){
        generateNewTetrimino();
        Logger::add("Client", "a généré un nouveau tetrimino");
        speedCounter++;
    }
    grid.setIsPiece(tetriminos.getForm(), true, tetriminos.getColor());
}

void Game::refreshGrid(){
    auto currentTime = std::chrono::steady_clock::now(); 
    Logger::add("Client", "est avant le if");
    if(std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastTime).count() >= speed){
        Logger::add("Client", "est dans le if");
        refreshGrid_();
        lastTime = currentTime;
    }
}

void Game::refreshGrid_(){
	if(!checkEndGame()){
    	insertTetriminos();
	}
	if(speedCounter % 10){
		setSpeed(getSpeed() * 0.95);
	}
    if(grid.checkYMove(tetriminos.getForm())){
        grid.setIsPiece(tetriminos.getForm(), false);
        grid.dropPiece(tetriminos.getForm());
    }
    else{
        Logger::add("Client", "avant tetriminosLanding");
        tetriminosLanding();
    }
}

void Game::tetriminosLanding(){
    Logger::add("Client", "avant setIsPiece");    
    grid.setIsPiece(tetriminos.getForm(), true, tetriminos.getColor());
    Logger::add("Client", "avant setInvalid");
    tetriminos.setInvalid();
    Logger::add("Client", "avant clearLine");
    int countClearLines = grid.clearLine();
    Logger::add("Client", "avant computingScore");
    computingScore(countClearLines);
    setMalusNumber(countClearLines);
    Logger::add("Client", "Ah mon malus est à:" + std::to_string(getMalusNumber()));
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
    insertTetriminos();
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
    Logger::add("Client", "avant le truc isValid");
	if(tetriminos.isValid()){
        Logger::add("Client", "rentre dans isValid");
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
            Logger::add("Client", "début default");
            setCombo(0);
            setScore(getScore() + 1); // For the landing of a Tertiminos 
            Logger::add("Client", "fin default");
            break;
    }

}

