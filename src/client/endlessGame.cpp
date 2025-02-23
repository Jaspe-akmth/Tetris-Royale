#include "endlessGame.hpp"

//TODO
EndlessGame::EndlessGame(){
    maxPlayers = 1;
};
void EndlessGame::addLB(int score){
    // push sur le server
}

void EndlessGame::computingScore(int numberLinesBreak, int playerIndex){
    Player& player = getPlayer(playerIndex);
    player.addCombo();
    switch (numberLinesBreak){
        case 1:
            player.addScore(40 * player.getCombo() + 1);
            break;
        case 2:
            player.addScore(100 * player.getCombo() + 1);
            break;
        case 3:
            player.addScore(300 * player.getCombo() + 1);
            break;
        case 4:
            player.addScore(1200 * player.getCombo() + 1);
            break;
        default:
            player.resetCombo();
            player.addScore(1); // For the landing of a Tertiminos 
            break;
    }

}

void EndlessGame::refreshGrid(){
    if (getSizeListPiece() % 10 == 0 && !getTetriminos().isValid()){
            setSpeed(getSpeed() * 0.95);
        }
    Game::refreshGrid();
}

EndlessGame::~EndlessGame(){
}

void EndlessGame::tetriminosLanding(){
    Game::tetriminosLanding();
    int countClearLines = grid.clearLine();
    computingScore(countClearLines, 0);
}

void EndlessGame::updateGridAndBroadcast(std::string grid, int linesBreak){
    
}