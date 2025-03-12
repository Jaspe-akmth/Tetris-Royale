#include "../include/endlessGame.hpp"

EndlessGame::EndlessGame(){}

void EndlessGame::computingScore(int numberLinesBreak){
    switch (numberLinesBreak){
        case 1:
            player.combo++;
            player.score += 40 * player.combo + 1;
            break;
        case 2:
            player.combo++;
            player.score += 100 * player.combo + 1;
            break;
        case 3:
            player.combo++;
            player.score += 300 * player.combo + 1;
            break;
        case 4:
            player.combo++;
            player.score += 1200 * player.combo + 1;
            break;
        default:
            player.combo = 0;
            //player.score++; // For the landing of a Tertiminos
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
