#include "../include/serverGame.hpp"


template<typename TypeGame>
ServerGame<TypeGame>::ServerGame(int gamePort, size_t nbPlayer):Server(gamePort), maxNbPlayer(nbPlayer){
	addLogs("### GameServer ###");
}

template<typename TypeGame>
ServerGame<TypeGame>::~ServerGame(){}



template<typename TypeGame>
statusInternetCode ServerGame<TypeGame>::handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index){
	if(request == "Give input"){
		int input;
		args >> input;
		addLogs("The input : " + std::to_string(input));
		games[index].userAction(input);
		// give it to right game
		data << statusInternetCode::SUCCESS_OK;
		return statusInternetCode::SUCCESS_OK;
	}
	else if (request == "Get Matchmaking"){
		data << statusInternetCode::SUCCESS_OK;
		data << playerName << observerName;
		addLogs("Data in playerName :");
		for(std::string elem:playerName)
			addLogs("    " + elem);
		addLogs("Data in observerName :");
		for(std::string elem:observerName)
			addLogs("    " + elem);
		return statusInternetCode::SUCCESS_OK;
	}
	else if (request == "Launch"){
		if (gameLaunched || index == getIndexFirstPlayerConnected()){
			auto temp = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
			int idPlayer;
			if(temp != idOfPlayerTCP.end())
				 idPlayer = temp - idOfPlayerTCP.begin();
			else 
				idPlayer = -1;
			data << statusInternetCode::LAUNCH << idPlayer; //BUG if connection is Player, observer, player
			gameLaunched = true;
			return statusInternetCode::LAUNCH;
		} 
	}
	else if(request == "Be Player"){
		std::string name;
		args >> name;
		data << statusInternetCode::SUCCESS_OK;
		if(playerName.size() + 1 <= maxNbPlayer)
		{
			playerName.push_back(name);
			games.push_back(TypeGame());
			idOfPlayerTCP.push_back(index);
			data << "Player";
			if (getIndexFirstPlayerConnected() == static_cast<size_t>(-1)){
				setIndexFirstPlayerConnected(index);
			}
		}
		else
		{
			observerName.push_back(name);
			data << "Observer";
		}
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

template<typename TypeGame>
void ServerGame<TypeGame>::getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores){
	for(TypeGame& game:games){
		grids.push_back(game.getGrid());
		combos.push_back(game.getPlayer().combo);
		scores.push_back(game.getPlayer().score);
	}
}

template<typename TypeGame>
void ServerGame<TypeGame>::disconnected(int index){
	if (idOfPlayerTCP.empty()){
		return;
	}
	auto indexInVectorPlayerTCP = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
	if (indexInVectorPlayerTCP == idOfPlayerTCP.begin()){
		setIndexFirstPlayerConnected(idOfPlayerTCP[1]);
	}
	else if (indexInVectorPlayerTCP == idOfPlayerTCP.end()){
		setIndexFirstPlayerConnected(-1);
	}
	idOfPlayerTCP.erase(indexInVectorPlayerTCP);
}