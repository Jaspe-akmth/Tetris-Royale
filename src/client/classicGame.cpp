#include "classicGame.hpp"


void ClassicGame::giveAndReceive(std::vector<std::vector<Cell>> grid, int idPlayer, int countClearLines){
    // grid analysis
    //give part 
    std::string message = "";
    int count = 0
    for(int i = 0; i < grid.size(); i++){
        for(int j = 0; j < grid[0].size(); j++){
            if (grid[i][j].getIsPiece()){
                message += "1"
            }
            else{
                message += "0"
            }
            count++;
            if (count % 10 == 0){
                //server.send()
                message = "";
            }
        }
    }
    // receive part 
}

//TODO trouver idPlayer
void ClassicGame::tetriminosLanding(){
    Game::tetriminosLanding();
    int countClearLines = grid.clearLine();
    computingScore(countClearLines, 0);
    int index = 8;
    if (countClearLines){
        giveAndReceive(getGrid().getGrid(), index);
    }
}
    //TODO maybe to move in class Game directly
void ClassicGame::computingScore(int numberLinesBreak, int playerIndex){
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