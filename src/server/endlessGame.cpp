#include "../include/endlessGame.hpp"

EndlessGame::EndlessGame(){}

void EndlessGame::computingScore(int numberLinesBreak){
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

void EndlessGame::refreshGrid(){
    if (getSizeListPiece() % 10 == 0 && !getTetriminos().isValid()){
            setSpeed(getSpeed() * 0.95);
        }
    Game::refreshGrid();
}

void EndlessGame::tetriminosLanding(){
    Logger::add("Client","into tetriminosLanding");
    Logger::add("Client", player.score);
    Game::tetriminosLanding();
    int countClearLines = grid.clearLine();
    Logger::add("Client", countClearLines);
    computingScore(countClearLines);
}

EndlessGame::~EndlessGame(){}
