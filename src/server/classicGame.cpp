#include "../include/classicGame.hpp"

void ClassicGame::executePower(Power type){
	// Ajoute le nombre de ligne malus
	//TODO checker le cas où 2 lignes viennent s'ajouter alors que un tetrimino n'est plus qu'a une ligne de l'atterissage 

	int malusNumber = static_cast<int>(type);
	if(malusNumber > 4){
		return;
	}
	else if(malusNumber !=4){
		malusNumber--;
	}
	Tetriminos tetriminosToCheck = getTetriminos();
	std::vector<Point> pointsTetriminosToCheck = tetriminosToCheck.getForm(); 
	Grid& gameGrid = getGrid();
	int posXOneCaseRandom = std::rand() % 10;

	for (int i=0; i<malusNumber; i++){
		for (int y = 0; y < gameGrid.getHeight(); y++){
			for (int x = 0; x < gameGrid.getWidth(); x++){
				if (y==0 && gameGrid[y][x].getIsPiece()){
					setState(1);
				}
				else if (y != 0){ 
					//Ca bloque ici mais je ne sais pas pourquoi? Peut être est ce parce que getGrid est à const (segmentation fault du côté du serveur)
					if(std::find(pointsTetriminosToCheck.begin(), pointsTetriminosToCheck.end(), Point(y, x)) == pointsTetriminosToCheck.end()){
						gameGrid[y-1][x] = gameGrid[y][x];
						gameGrid[y][x].setIsPiece(false);
					}
					else{
						//Pass
					}
				}
			}
		}

		int y = gameGrid.getHeight()-1;
		for (int x = 0; x <= gameGrid.getWidth()-1; x++){
			if(x == posXOneCaseRandom){ //TODO make a set 
				gameGrid[y][x] = Cell{Point{y, x}, "black", false, 1};
			}
			else{
				gameGrid[y][x] = Cell{Point{y, x}, "grey", true, 1};
			}   
		}
		if (tetriminosToCheck.isValid() && !gameGrid.checkYMove(pointsTetriminosToCheck)){
			tetriminosToCheck.setInvalid();
		}
	}
}

