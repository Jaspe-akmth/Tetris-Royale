#include "../include/endlessGame.hpp"

//TODO
EndlessGame::EndlessGame(sf::TcpSocket& clientSocket): Game(clientSocket){
    maxPlayers = 1;
};
void EndlessGame::addLB(int score){
    // push sur le server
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
    Logger::add("into tetriminosLanding");
    Game::tetriminosLanding();
    int countClearLines = grid.clearLine();
    // computingScore(countClearLines); TODO
}

void EndlessGame::updateGridAndBroadcast(std::string grid, int linesBreak){
    
}

void EndlessGame::giveToServer(std::vector<std::vector<Cell>> grid, int countClearLines){
    //grid analysis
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
    Logger::add("Voici la taille du message à envoyer" + std::to_string(messageGrid.size()));
    Logger::add("Voici le message à envoyer de la part du client:" + messageGrid);
    sendPacket << messageGrid << countClearLines;
    clientSocket.send(sendPacket);
}
