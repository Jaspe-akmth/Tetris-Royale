#include "../include/royaleCompetitionGame.hpp"

RoyalCompetitionGame::RoyalCompetitionGame() : ClassicGame() {}

RoyalCompetitionGame::~RoyalCompetitionGame(){}

void RoyalCompetitionGame::invertControlsForNextBlocks(int numberOfPieces) {
    setBlocksToInvertControls(numberOfPieces); 
	Logger::add("RoyalGame", blocksToInvertControls);
}

void RoyalCompetitionGame::blockControlsForNextBlocks(int numberOfPieces) {
    setBlocksToBlockControls(numberOfPieces);
	Logger::add("RoyalGame", blocksToBlockControls);
}
void RoyalCompetitionGame::transformNextPieces(int numberOfPieces) {
    setBlocksToTransform(numberOfPieces);
}

void RoyalCompetitionGame::userAction(int input) { 

	Logger::add("RoyalGame", "Input before Block :", ' ');
	Logger::add("RoyalGame", input);
    if (blocksToBlockControls > 0 && input != -1) {
		//Logger::add("RoyalGame", "Block SUccesfull");
        //Game::userAction('.'); 
		blocksToBlockControls--;
        return;
    }

	Logger::add("RoyalGame", "Input before Inversion :", ' ');
	Logger::add("RoyalGame", input);
	if (blocksToInvertControls > 0) {
        switch (input) {
            case 'a':
            case 'q':
                input = 'd';
                break;

            case 'd':
                input = 'a';
                break;

            case 'j':
            case 'z':
                input = 'k';
                break;

            case 'k':
            case 'w':
                input = 'j';
                break;
			default:
				blocksToInvertControls++;
        }
		Logger::add("RoyalGame", "Input after Inversion :", ' ');
		Logger::add("RoyalGame", input);
		blocksToInvertControls--;
    }    

    // Call the base class method to handle the input
    Game::userAction(input); // TODO Should call Game::userAction
}

void RoyalCompetitionGame::computingScore(int numberLinesBreak){
    if (getScore() == MAXENERGY){
        return;
    }
    else{
        ClassicGame::computingScore(numberLinesBreak);
        if (getScore() > MAXENERGY){
            setScore(MAXENERGY);
        }
    }
}

void RoyalCompetitionGame::adjustSpeedTemporarily(float factor, int duration) { // combinaison de increase et decrease
    setOriginalSpeed(getSpeed());
    setTemporarySpeed(getOriginalSpeed() * factor);
    setTemporarySpeedDuration(duration);
    setSpeed(temporarySpeed);
}

void RoyalCompetitionGame::refreshGrid() { 
    if (temporarySpeedDuration > 0) {
        temporarySpeedDuration--;
        if (temporarySpeedDuration == 0) {
            setSpeed(originalSpeed);
        }
	}
    Game::refreshGrid();
}

void RoyalCompetitionGame::generateNewTetrimino() {
    if (blocksToTransform > 0) {
        TetriminoType newType = TetriminoType::Single; // Utilisez le nouveau type Single
        setTetriminos(Tetriminos(newType, Point(getGrid().getWidth()/2, 2)));
        blocksToTransform--;
    } else {
        Game::generateNewTetrimino();
    }
}

void RoyalCompetitionGame::executePower(Power type) {
	//Should handle energy level
	//Should use setter
    switch (type) {
		case Power::INVERT_CTRL: // Malus: Inverser les contrôles
			Logger::add("RoyalGame", "Does the inversion");
            invertControlsForNextBlocks(); //should directly use setter
            break;
		case Power::BLOCK_CTRL: // Malus: Bloquer les contrôles
			Logger::add("RoyalGame", "Does the blocking");
            blockControlsForNextBlocks();//should directly use setter
            break;
		case Power::TRANSFORM_PIECES: // Malus: Transformer les pièces
            transformNextPieces();//should directly use setter
            break;
		case Power::INCR_SPEED: // Bonus: Augmenter la vitesse temporairement
            adjustSpeedTemporarily(0.001, 50); // 50 == Move 
            break;
		case Power::DECR_SPEED: // Malus: Réduire la vitesse temporairement
            adjustSpeedTemporarily(20, 50); // == Move
            break;
		case Power::LIGHTNING: // Malus: Frapper la foudre
            strikeLightning();
            break;
		case Power::FLASH: // Bonus: Flash
			// On doit trouver un truc
            break;
        default:
            break;
    }
}




void RoyalCompetitionGame::strikeLightning() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> disX(0, getGrid().getWidth() - 2); 
    std::uniform_int_distribution<> disY(0, getGrid().getHeight() - 2);

    int x = disX(gen);
    int y = disY(gen);
    
	for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            int targetX = x + i;
            int targetY = y + j;
            if (getGrid()[targetY][targetX].getIsPiece()) {
                if (targetX < getGrid().getWidth() && targetY < getGrid().getHeight()) {           
                    getGrid()[targetY][targetX].setIsPiece(false); 
                    getGrid()[targetY][targetX].setColor("black"); 
                }
            }
        }
    } 
}
