#include "../include/classicGame.hpp"


//TODO trouver idPlayer
void ClassicGame::tetriminosLanding(){
    Game::tetriminosLanding();
    int countClearLines = grid.clearLine();
    computingScore(countClearLines, 0);
    giveToServer(getGrid().getGrid(), countClearLines);
}


void ClassicGame::receiveMalus(int malusNumber) {
    // Ajoute le nombre de ligne malus
    int malus;
    if (malusNumber == 1){malus = 0;}
    else if (malusNumber == 2){malus = 1;}
    if (malusNumber == 3){malus = 2;}
    if (malusNumber == 4){malus = 4;}
    for (int i=0; i<malus; i++){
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
