#include "../include/serverGame.hpp"


template<typename TypeGame>
ServerGame<TypeGame>::ServerGame(int gamePort, int nbPlayer):Server(gamePort){
	addLogs("### GameServer ###");
	for (size_t i=0 ; i<nbPlayer; i++){
			games.push_back(TypeGame());
	}
}

template<typename TypeGame>
ServerGame<TypeGame>::~ServerGame(){}



template<typename TypeGame>
statusInternetCode ServerGame<TypeGame>::handleRequest(std::string request, sf::Packet args, sf::Packet& data, int index){
	if(request == "Give input"){
		int input;
		args >> input;
		games[index].userAction(input);
		// give it to right game
		data << statusInternetCode::SUCCESS_OK;
		return statusInternetCode::SUCCESS_OK;
	}
	else if (request == "Get Matchmaking"){
		data << statusInternetCode::SUCCESS_OK;
		data << playerName;
		addLogs("Data in playerName :");
		for(std::string elem:playerName)
			addLogs("    " + elem);
		return statusInternetCode::SUCCESS_OK;
	}
	else if (request == "Launch"){
		if (index == 0){
			data << statusInternetCode::LAUNCH;
			return statusInternetCode::LAUNCH;
		} 
	}
	else if(request == "Be Player"){
		std::string name;
		args >> name;
		playerName.push_back(name);
		for(std::string elem:playerName)
			addLogs("    " + elem);
		data << statusInternetCode::SUCCESS_OK;
		return statusInternetCode::SUCCESS_OK;
	}
	else if(request == "Be Observer"){
		std::string name;
		args >> name;
		observerName.push_back(name);
		data << statusInternetCode::SUCCESS_OK;
		return statusInternetCode::SUCCESS_OK;
	}
	else if(request == "Get Game"){
		std::vector<Grid> grids;
		std::vector<int> combos, scores;
		getGameData(grids, combos, scores);
		data << statusInternetCode::SUCCESS_OK<< grids << combos << scores;
		return statusInternetCode::SUCCESS_OK;
	}
	data << statusInternetCode::NOT_FOUND;
	return statusInternetCode::NOT_FOUND;
}

<<<<<<< Updated upstream
template<typename TypeGame>
void ServerGame<TypeGame>::getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores){
	for(TypeGame game:games){
		grids.push_back(game.getGrid());
		combos.push_back(game.getPlayer().combo);
		scores.push_back(game.getPlayer().score);
=======
void ServerGame::getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores){
	int count = 0;
	for(std::shared_ptr<Game>& game:games){
		addLogs(count++);
		grids.push_back(game->getGrid());
		combos.push_back(game->getPlayer().combo);
		scores.push_back(game->getPlayer().score);
>>>>>>> Stashed changes
	}
}
