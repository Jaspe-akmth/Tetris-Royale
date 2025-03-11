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
		auto idPlayer = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
		auto numPlayer = idPlayer - idOfPlayerTCP.begin();
		if (typeid(*this).name() == "RoyalCompetitionGame"){
			addLogs("Mon type est RoyalCompetition");
			if (input == 'b'){
				games[numPlayer].executeMalus(games[numPlayer].getGrid());
			}
			else if (input == 'm'){
				games[numPlayer].executeBonus(games[games.getTargetedPlayerSpell().getGrid()]);
			}
			else if (input == 't'){
				int newTargetedPlayerSpell;
				args >> newTargetedPlayerSpell;
				if (newTargetedPlayerSpell < idOfPlayerTCP.data() && newTargetedPlayerSpell != numPlayer){
					games[numPlayer].setTargetedPlayerSpell(newTargetedPlayerSpell);
				}
			}
		}
		if (input != 'b' && input != 'm'){
			addLogs("The input : " + std::to_string(input));
			if (typeid(*this).name() == "DuelGame" || typeid(*this).name() == "ClassicGame"){
				games[numPlayer].userAction(input);
				games[numPlayer].executeMalus(games[games.getTargetedPlayerSpell()].getGrid(), games[numPlayer].getMalusNumber());
				games[numPlayer].setMalusNumber(0);
			}
			games[numPlayer].userAction(input);
			// give it to right game
			data << statusInternetCode::SUCCESS_OK;
			return statusInternetCode::SUCCESS_OK;
		}
	}
	else if (request == "Get Matchmaking"){
		if (gameLaunched){
			return launch(data, index);
		}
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
		return launch(data, index);
	}
	else if(request == "Be Player"){
		std::string name;
		args >> name;
		data << statusInternetCode::SUCCESS_OK;
		if(playerName.size() + 1 <= maxNbPlayer)
		{
			playerName.push_back(name);
			games.push_back(TypeGame());
			if (games.data() != 1){
				games.back().setTargetedPlayerSpell(std::rand() % games.data()-1)
			}
			idOfPlayerTCP.push_back(index);
			data << "Player";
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
void ServerGame<TypeGame>::disconnected(size_t index){
	auto indexInVectorPlayerTCP = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
	if (indexInVectorPlayerTCP == idOfPlayerTCP.end()){
		return; 
	}
	idOfPlayerTCP.erase(indexInVectorPlayerTCP);
	for(size_t newIndex = 0; newIndex < idOfPlayerTCP.size(); newIndex++){
		if (index < idOfPlayerTCP[newIndex]){
			idOfPlayerTCP[newIndex] -= 1;
		}
	}
	Server::disconnected(index);
}

template<typename TypeGame>
statusInternetCode ServerGame<TypeGame>::launch(sf::Packet& data, size_t index){
	if (gameLaunched || (!idOfPlayerTCP.empty()  && index == idOfPlayerTCP[0])){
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
	return statusInternetCode::BAD_REQUEST;
}
