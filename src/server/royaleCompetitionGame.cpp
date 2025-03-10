#include "../include/royaleCompetitionGame.hpp"
#include "../include/displayer.hpp"
#include <vector> 
#include <thread>
#include <random>

RoyalCompetitionGame::RoyalCompetitionGame() : ClassicGame() {}

void RoyalCompetitionGame::receiveMalus(int malus){
    typeOfMalus=malus;

} 

void RoyalCompetitionGame::invertControlsForNextBlocks(int numberOfBlocks) {
    blocksToInvertControls = numberOfBlocks;
}

void RoyalCompetitionGame::blockControlsForNextBlocks( int numberOfBlocks) {
    blocksToBlockControls = numberOfBlocks;
}
void RoyalCompetitionGame::transformNextPieces(int numberOfPieces) {
    piecesToTransform = numberOfPieces;
}

void RoyalCompetitionGame::userAction(int input) { 
    if (blocksToBlockControls > 0) {
        Game::userAction('.'); 
        blocksToBlockControls--;
        return;
    }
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
        }
        
    }    
    
    Game::userAction(input); 
    blocksToInvertControls--;
}

// void RoyalCompetitionGame::reduceSpeedTemporarily(float factor, int duration) {
//     originalSpeed = getSpeed();
//     temporarySpeed = originalSpeed * factor;
//     temporarySpeedDuration = duration;
//     setSpeed(temporarySpeed);
// }
// void RoyalCompetitionGame::increaseSpeedTemporarily(float factor, int duration) {
//     originalSpeed = getSpeed();
//     temporarySpeed = originalSpeed / factor; // Augmente la vitesse en divisant par le facteur
//     temporarySpeedDuration = duration;
//     setSpeed(temporarySpeed);
// }
void RoyalCompetitionGame::adjustSpeedTemporarily(float factor, int duration) { // combinaison de increase et decrease
    originalSpeed = getSpeed();
    temporarySpeed = originalSpeed * factor;
    temporarySpeedDuration = duration;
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
    if (piecesToTransform > 0) {
        TetriminoType newType = TetriminoType::Single; // Utilisez le nouveau type Single
        setTetriminos(Tetriminos(newType, Point(grid.getWidth()/2, 2)));
        piecesToTransform--;
    } else {
        Game::generateNewTetrimino();
    }
}
void RoyalCompetitionGame::applyMalusOrBonus(int type, float factor, int duration, int numberOfBlocks, int numberOfPieces) {
    switch (type) {
        case 1: // Malus: Inverser les contrôles
            invertControlsForNextBlocks(numberOfBlocks);
            break;
        case 2: // Malus: Bloquer les contrôles
            blockControlsForNextBlocks(numberOfBlocks);
            break;
        case 3: // Malus: Transformer les pièces
            transformNextPieces(numberOfPieces);
            break;
        case 4: // Bonus: Augmenter la vitesse temporairement
            adjustSpeedTemporarily(factor, duration);
            break;
        case 5: // Malus: Réduire la vitesse temporairement
            adjustSpeedTemporarily(factor, duration);
            break;
        default:
            break;
    }
}



/*
void RoyalCompetitionGame::strikeLightning(Displayer displayer) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> disX(0, getGrid().getWidth() - 2); // Assurez-vous que la zone 2x2 reste dans les limites
    std::uniform_int_distribution<> disY(0, getGrid().getHeight() - 2);
    int x = disX(gen);
    int y = disY(gen);
    //TODO touché une zone remplie
    flash(5,displayer);
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            int targetX = x + i;
            int targetY = y + j;
            if (targetX < getGrid().getWidth() && targetY < getGrid().getHeight()) {           
                getGrid()[targetY][targetX].setIsPiece(false); 
                getGrid()[targetY][targetX].setColor("black"); 
            }
        }
    } 
}

void RoyalCompetitionGame::flash(int duration, Displayer displayer) {
    Grid temporaire = getGrid(); // Obtenir un objet de type Grid
    Grid white("white"); // Créer un nouvel objet Grid pour la grille blanche
    
    // Utilisez Displayer pour afficher la grille blanche
    for (WINDOW* window : displayer.getWindowsGame()) {
        displayer.displayGrid(window, white);
    }
    
    // Simulate a delay for the flash effect
    std::this_thread::sleep_for(std::chrono::milliseconds(duration));
    
    // Utilisez Displayer pour réinitialiser la grille à son état d'origine
    for (WINDOW* window : displayer.getWindowsGame()) {
        displayer.displayGrid(window, temporaire);
    }
}*/
