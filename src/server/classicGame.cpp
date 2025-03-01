#include "../include/classicGame.hpp"


//TODO trouver idPlayer
void ClassicGame::tetriminosLanding(){
    Game::tetriminosLanding();
    int countClearLines = grid.clearLine();
    computingScore(countClearLines, 0);
    giveToServer(getGrid().getGrid(), countClearLines);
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



void ClassicGame::receiveMalus(int malusNumber) {
    // A modifié en fonction du reste du code.
    for (int i=0; i<malusNumber; i++){
        for (int y = 0; y < grid.getHeight(); y++){
            for (int x = 0; x < grid.getWidth(); x++){
                if (y-1 != -1){ 
                    grid[y-1][x] = grid[y][x];
                    grid[y][x].setIsPiece(false);
                }
            }
        }
        int y = grid.getHeight()-1;
        for (int x = 0; x < grid.getWidth()-1; x++){
            grid[y][x] = Cell{Point{x, y}, "grey", true, 1};
        }
    }
}
