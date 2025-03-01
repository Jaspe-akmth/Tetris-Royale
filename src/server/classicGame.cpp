#include "../include/classicGame.hpp"


void ClassicGame::giveToServer(std::vector<std::vector<Cell>> grid, int countClearLines){
    // grid analysis
    //give part 
    std::string messageGrid;
    sf::Packet sendPacket;
    for(size_t i = 0; i < grid.size(); i++){
        for(size_t j = 0; j < grid[0].size(); j++){
            if (grid[i][j].getIsPiece()){
                messageGrid += "1";
            }
            else{
                messageGrid += "0";
            }
        }
    }
    sendPacket << messageGrid << countClearLines;
    // socket.send(sendPacket)
}

//TODO trouver idPlayer
void ClassicGame::tetriminosLanding(){
    Game::tetriminosLanding();
    int countClearLines = grid.clearLine();
    // computingScore(countClearLines);
    giveToServer(getGrid().getGrid(), countClearLines);
}
