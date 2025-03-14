#include "../include/classicGame.hpp"

void ClassicGame::executePower(Power type, int malusNumber){
        // Ajoute le nombre de ligne malus
    //TODO checker le cas où 2 lignes viennent s'ajouter alors que un tetrimino n'est plus qu'a une ligne de l'atterissage 
    int malus = malusNumber;
    Logger::add("Client", "on rentre dans executePower" + std::to_string(malus));
    if (malusNumber == 0){return ;}
    else if (malusNumber == 1){malus = 0;}
    else if (malusNumber == 2){malus = 1;}
    else if (malusNumber == 3){malus = 2;}
    else if (malusNumber == 4){malus = 4;}
    Logger::add("Client", "Je suis dans executePower");
    Tetriminos tetriminosToCheck = getTetriminos();
    std::vector<Point> pointsTetriminosToCheck = tetriminosToCheck.getForm(); 
    Grid& gameGrid = getGrid();
    int posXOneCaseRandom = std::rand() % 10;
    for (int i=0; i<malus; i++){
        for (int y = 0; y < gameGrid.getHeight(); y++){
            for (int x = 0; x < gameGrid.getWidth(); x++){
                if (y==0 && gameGrid[y][x].getIsPiece()){
                    Logger::add("Client", "Je suis mort!");
                    setState(1);
                }
                else if (y != 0){ 
                    Logger::add("Client", "Je suis dans la boucle en pleine execution");                    
                    //Ca bloque ici mais je ne sais pas pourquoi? Peut être est ce parce que getGrid est à const (segmentation fault du côté du serveur)
                    gameGrid[y-1][x] = gameGrid[y][x];
                    gameGrid[y][x].setIsPiece(false);
                }
            }
        }
        Logger::add("Client", "lalala");
        int y = gameGrid.getHeight()-1;
        for (int x = 0; x <= gameGrid.getWidth()-1; x++){
            Logger::add("Client", "I'am here"); 
            Logger::add("Client", typeid(gameGrid[y][x]).name());
            if(x == posXOneCaseRandom){ //TODO make a set 
                gameGrid[y][x] = Cell{Point{x, y}, "black", false, 1};
            }
            else{
                gameGrid[y][x] = Cell{Point{x, y}, "grey", true, 1};
            }   
        }
        if (tetriminosToCheck.isValid() && !gameGrid.checkYMove(pointsTetriminosToCheck)){
            tetriminosToCheck.setInvalid();
        }
        Logger::add("Client", "Tout s'est bien passé dans Execute Power"); 
    }
}
    
