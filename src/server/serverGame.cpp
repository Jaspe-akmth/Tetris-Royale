#include "../include/serverGame.hpp"



ServerGame::ServerGame(int gamePort, int nbPlayer, std::string typeGame):Server(gamePort){
	addLogs("### GameServer ###");
	for (size_t i=0 ; i<nbPlayer; i++){
		if (typeGame == "Endless"){
			games.push_back(std::make_shared<Game>(EndlessGame()));
		}
		else if (typeGame == "Dual"){
			games.push_back(std::make_shared<Game>(DuelGame()));
		}
		else if (typeGame == "Classic"){
			games.push_back(std::make_shared<Game>(ClassicGame()));
		}
		else{
			games.push_back(std::make_shared<Game>(RoyalCompetitionGame()));
		}
	}
}

ServerGame::~ServerGame(){}



statusInternetCode ServerGame::handleRequest(std::string request, sf::Packet args, sf::Packet& data, int index){
	if(request == "Give input"){
		int input;
		args >> input;
		games[index]->userAction(input);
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

void ServerGame::getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores){
	for(std::shared_ptr<Game> game:games){
		grids.push_back((*game).getGrid());
		combos.push_back((*game).getPlayer().combo);
		scores.push_back((*game).getPlayer().score);
	}
}
