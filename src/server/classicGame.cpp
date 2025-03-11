#include "../include/classicGame.hpp"

//TODO trouver idPlayer
void ClassicGame::tetriminosLanding(){
    Game::tetriminosLanding();
    int countClearLines = grid.clearLine();
    setMalusNumber(countClearLines);
    computingScore(countClearLines);
}
    //TODO maybe to move in class Game directly
void ClassicGame::computingScore(int numberLinesBreak){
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

void ClassicGame::executeMalus(Grid& gridTargetedPlayerSpell, int malusNumber){
        // Ajoute le nombre de ligne malus
    int malus;
    if (malusNumber == 1){malus = 0;}
    else if (malusNumber == 2){malus = 1;}
    if (malusNumber == 3){malus = 2;}
    if (malusNumber == 4){malus = 4;}
    for (int i=0; i<malus; i++){
        for (int y = 0; y < gridTargetedPlayerSpell.getHeight(); y++){
            for (int x = 0; x < gridTargetedPlayerSpell.getWidth(); x++){
                if (y-1 != -1){ 
                    gridTargetedPlayerSpell[y-1][x] = gridTargetedPlayerSpell[y][x];
                    gridTargetedPlayerSpell[y][x].setIsPiece(false);
                }
            }
        }
        int y = gridTargetedPlayerSpell.getHeight()-1;
        for (int x = 0; x < gridTargetedPlayerSpell.getWidth()-1; x++){
            gridTargetedPlayerSpell[y][x] = Cell{Point{x, y}, "grey", true, 1};
        }
    }
}
    
