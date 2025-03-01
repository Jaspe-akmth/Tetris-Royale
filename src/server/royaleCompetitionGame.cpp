#include "../include/royaleCompetitionGame.hpp"

RoyalCompetitionGame::RoyalCompetitionGame() : ClassicGame() {}

void RoyalCompetitionGame::invertControlsForNextBlocks(int numberOfBlocks) {
    blocksToInvertControls = numberOfBlocks;
}

void RoyalCompetitionGame::blockControlsForNextBlocks( int numberOfBlocks) {
    blocksToBlockControls = numberOfBlocks;
}
void RoyalCompetitionGame::transformNextPieces(int numberOfPieces) {
    piecesToTransform = numberOfPieces;
}

void RoyalCompetitionGame::handleInput( int input) {
    if (blocksToBlockControls > 0) {
        // Bloquer les commandes
        //blocksToBlockControls--;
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
        //blocksToInvertControls--; trouvé a quel moment faut décrementer
    }    

    // Call the base class method to handle the input
    userAction(input);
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
void RoyalCompetitionGame::adjustSpeedTemporarily(float factor, int duration) {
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
    ClassicGame::refreshGrid();
}
//TODO a arrangé 
// void RoyalCompetitionGame::generateNewTetrimino() {
//     if (piecesToTransform > 0) {
//         // Transform the next piece into a 1x1 block
//         TetriminoType newType = TetriminoType::Single; // Utilisez le nouveau type Single
//         tetriminos = Tetriminos(newType, Point(grid.getWidth()/2, 2));
//         piecesToTransform--;
//     } else {
//         ClassicGame::generateNewTetrimino();
//     }
// }