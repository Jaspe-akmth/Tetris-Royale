#include "../include/royaleCompetitionGame.hpp"
#include "../include/displayer.hpp"
#include <vector> 
#include <thread>
#include <random>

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

void RoyalCompetitionGame::handleInput(int input) { //TODO shoudl override userAction
    if (blocksToBlockControls > 0) {
        userAction('.'); //TODO Warning when func name'll be change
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

    // Call the base class method to handle the input
    userAction(input); // TODO Should call Game::userAction
    blocksToInvertControls--;
}

void RoyalCompetitionGame::computingScore(int numberLinesBreak){
    switch (numberLinesBreak){
        case 1:
            setCombo(getCombo() + 1);
            setScore(40 * getCombo());
            break;
        case 2:
            setCombo(getCombo() + 2);
            setScore(getScore() + 100 * getCombo());
            break;
        case 3:
            setCombo(getCombo() + 3); 
            setScore(getScore() + 300* getCombo());
            break;
        case 4:
            setCombo(getCombo() + 4);
            setScore(getScore() + 1200 * getCombo());
            break;
        default:
            setCombo(0);
            break;
    }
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
//TODO a arrangé 
void RoyalCompetitionGame::generateNewTetrimino() {
    if (piecesToTransform > 0) {
        TetriminoType newType = TetriminoType::Single; // Utilisez le nouveau type Single
        setTetriminos(Tetriminos(newType, Point(grid.getWidth()/2, 2)));
        piecesToTransform--;
    } else {
        Game::generateNewTetrimino();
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

void RoyalCompetitionGame::executeMalus(Grid& gridTargetedPlayerSpell){
    int chooseMalus = std::rand() % 6;
    if (getScore() < 200){
        return;
    }
    switch(chooseMalus){
        case 0:
            invertControlsForNextBlocks();
        case 1:
            blockControlsForNextBlocks();
        case 2:
            transformNextPieces();
        case 3:
            handleInput();
        case 4:
            adjustSpeedTemporarily();
        case 5:
            generateNewTetrimino();
    }
    setScore(getScore() - 200);
}

void RoyalCompetitionGame::executeBonus(Grid& gridTargetedPlayerSpell){
    int chooseBonus = std::rand() % 6;
    switch(chooseBonus){
        case 0:
            adjustSpeedTemporarily();
        case 1:
            generateNewTetrimino();
    }
}