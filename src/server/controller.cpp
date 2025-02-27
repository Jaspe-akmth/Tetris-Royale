#include "../include/controller.hpp"

void Controller::handleDataFromServer(std::string data){
	//gère la data

	//Pseudo Code
	//for(size_t i=0; i<games.size(); ++i)
	//	giveGamesMove(moves[i], games[i]);
}

void Controller::giveGameMove(int move, std::shared_ptr<Game> game){
	game->userAction(move);	
}

std::vector<Grid> Controller::getGrids() const {
	std::vector<Grid> grids;
	for(size_t i=0; i<games.size(); ++i)
		grids.push_back(games[i]->getGrid());
	return grids;
}
