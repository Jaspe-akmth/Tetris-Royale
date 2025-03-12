#include "../include/classicGame.hpp"

//TODO trouver idPlayer
void ClassicGame::tetriminosLanding(){
    Logger::add("Client", "Nouveau commentaire fait pour voir si rentre dans tetriminosLanding de ClassicGame");
    Game::tetriminosLanding();
    int countClearLines = grid.clearLine();
    setMalusNumber(countClearLines);
    computingScore(countClearLines);
}
    //TODO maybe to move in class Game directly
void ClassicGame::computingScore(int numberLinesBreak){
    Logger::add("Client", "Nouveau commentaire fait pour voir si rentre dans computingScore de ClassicGame ");
    switch (numberLinesBreak){
        case 1:
            setCombo(getCombo() + 1);
            setScore(getScore() + 40 * getCombo());
            break;
        case 2:
            setCombo(getCombo() + 2);
            setScore(getScore() + 100 * getCombo());
            break;
        case 3:
            setCombo(getCombo() + 3); 
            setScore(getScore() + 300* getCombo());
            break;
        case 4:
            setCombo(getCombo() + 4);
            setScore(getScore() + 1200 * getCombo());
            break;
        default:
            setCombo(0);
            break;
    }
}

void ClassicGame::executeMalus(int malusNumber){
        // Ajoute le nombre de ligne malus
    //TODO checker le cas où 2 lignes viennent s'ajouter alors que un tetrimino n'est plus qu'a une ligne de l'atterissage 
    int malus;
    if (malusNumber == 0){return ;}
    if (malusNumber == 1){malus = 0;}
    else if (malusNumber == 2){malus = 1;}
    else if (malusNumber == 3){malus = 2;}
    else if (malusNumber == 4){malus = 4;}
    std::cout << "je suis dans executeMalus"<< malusNumber <<std::endl;
    Tetriminos tetriminosToCheck = getTetriminos();
    std::vector<Point> pointsTetriminosToCheck = tetriminosToCheck.getForm(); 
    Grid& gameGrid = getGrid();
    std::vector<std::vector<Cell>> ourGrid = getGrid().getGrid();
    int posXOneCaseRandom = std::rand() % 10;
    for (int i=0; i<malus; i++){
        for (int y = 0; y < gameGrid.getHeight(); y++){
            for (int x = 0; x < gameGrid.getWidth(); x++){
                if (y==0 && ourGrid[y][x].getIsPiece()){
                    std::cout << "ne rentre pas dedans" << std::endl;
                    setState(1);
                }
                else{ 
                    std::cout<<"youhou"<< std::endl;
                    //Ca bloque ici mais je ne sais pas pourquoi? Peut être est ce parce que getGrid est à const (segmentation fault du côté du serveur)
                    ourGrid[y-1][x] = ourGrid[y][x];
                    ourGrid[y][x].setIsPiece(false);
                }
            }
        }
        std::cout<<"lalala"<< std::endl;
        int y = gameGrid.getHeight()-1;
        for (int x = 0; x < gameGrid.getWidth()-1; x++){
            std::cout<<"I am here" << std::endl; 
            std::cout << typeid(ourGrid[y][x]).name() << std::endl;
            if(x == posXOneCaseRandom){ //TODO make a set 
                ourGrid[y][x] = Cell{Point{x, y}, "black", false, 1};
            }
            else{
                ourGrid[y][x] = Cell{Point{x, y}, "grey", true, 1};
            }   
        }
        if (tetriminosToCheck.isValid() && !gameGrid.checkYMove(pointsTetriminosToCheck));{
            tetriminosToCheck.setInvalid();
        }
    }
}
    
