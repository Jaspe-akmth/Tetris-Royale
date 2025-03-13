#include "../include/classicGame.hpp"


// void ClassicGame::giveToServer(std::vector<std::vector<Cell>> grid, int countClearLines){
//     // grid analysis
//     //give part 
//     std::string messageGrid;
//     sf::Packet sendPacket;
//     for(size_t i = 0; i < grid.size(); i++){
//         for(size_t j = 0; j < grid[0].size(); j++){
//             if (grid[i][j].getIsPiece()){
//                 messageGrid += "1";
//             }
//             else{
//                 messageGrid += "0";
//             }
//         }
//     }
//     sendPacket << messageGrid << countClearLines;
//     // socket.send(sendPacket)
// }

//TODO trouver idPlayer
void ClassicGame::tetriminosLanding(){
    Game::tetriminosLanding();
    int countClearLines = grid.clearLine();
    computingScore(countClearLines, 0);
    //giveToServer(getGrid().getGrid(), countClearLines);
}
    //TODO maybe to move in class Game directly
void ClassicGame::computingScore(int /*numberLinesBreak*/, int /*playerIndex*/){
    // switch (numberLinesBreak){
    //     case 1:
    //         player.addScore(40 * player.getCombo() + 1);
    //         break;
    //     case 2:
    //         player.addScore(100 * player.getCombo() + 1);
    //         break;
    //     case 3:
    //         player.addScore(300 * player.getCombo() + 1);
    //         break;
    //     case 4:
    //         player.addScore(1200 * player.getCombo() + 1);
    //         break;
    //     default:
    //         player.resetCombo();
    //         break;
    // }
}

void ClassicGame::receiveMalus(int malusNumber) {
    // Ajoute le nombre de ligne malus
    int malus;
    if (malusNumber == 1){malus = 0;}
    else if (malusNumber == 2){malus = 1;}
    else if (malusNumber == 3){malus = 2;}
    else if (malusNumber == 4){malus = 4;}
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
