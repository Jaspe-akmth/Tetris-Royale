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

template <typename... Args>
int Controller::choiceServices(std::string choice, Args&&... args) {
	if (choice == "New Account" && db.createUser(std::forward<Args>(args)...)) {
		return OKAY;
	} 
	else if (choice == "Get Account" && db.loginUser(std::forward<Args>(args)...)){
		return OKAY;
	}
	else if (choice == "New Friend" && db.addFriend(std::forward<Args>(args)...)) {
		return OKAY;
	} 
	else if (choice == "Del Friend" && db.removeFriend(std::forward<Args>(args)...)) {
		return OKAY;
	} 
	else if (choice == "Get Friend"){
		//db.retrieveFriends(std::forward<Args>(args)...);
	} 
	else if (choice == "Get Chat") {
		//db.getMessages(std::forward<Args>(args)...);
	} 
	else if (choice == "Get LB") {
		db.getLeaderboardForEndless(std::forward<Args>(args)...);
	} 
	else if (choice == "New Game") {
		
	} 
	else if (choice == "Join Game") {
		//db.completeGame(std::forward<Args>(args)...);
	} 
	else if (choice == "Give input"){
		
	} 
	else if (choice == "Exit") {
		//closeProgram();
	}
	else{
		return NOT_FOUND;
	}
}

template <typename T>

void Controller::addGame(){
	games.push_back(std::make_shared<T>());
}

void Controller::startGame(){
	for(size_t i=0; i<games.size(); ++i)
		games[i]->startParty();
}
