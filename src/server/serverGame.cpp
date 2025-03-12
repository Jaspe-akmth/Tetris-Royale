#include "../include/serverGame.hpp"

template<typename TypeGame>
ServerGame<TypeGame>::ServerGame(int gamePort, size_t nbPlayer, std::string typeGame): Server(gamePort), typeGame(typeGame), maxNbPlayer(nbPlayer){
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
		Game& ourGame = games[numPlayer]; 
		addLogs("avant le typeid");
		addLogs(typeid(*this).name());
		if (getTypeGame() ==  "Royal"){
			addLogs("Mon type est RoyalCompetition");
			if (input == 'b'){
				ourGame.executeBonus(ourGame);
			}
			else if (input == 'm'){
				ourGame.executeMalus(games[ourGame.getTargetedPlayerSpell()]);
			}
		}
		if (input == 't'){
			int newTargetedPlayerSpell;
			args >> newTargetedPlayerSpell;
			if (static_cast<size_t>(newTargetedPlayerSpell) < idOfPlayerTCP.size() && newTargetedPlayerSpell != numPlayer){
				ourGame.setTargetedPlayerSpell(newTargetedPlayerSpell);
			}
		}
		if (input != 'b' && input != 'm' && input != 't'){
			addLogs("The input : " + std::to_string(input));
			if (getTypeGame() == "Duel" || getTypeGame() == "Classic"){ 
				addLogs("Mon type est classic ou duel");
				ourGame.userAction(input);
				addLogs("après userAction");
				addLogs(ourGame.getMalusNumber());
				addLogs(ourGame.getTargetedPlayerSpell());
				if (ourGame.getMalusNumber() > 0){
					data << static_cast<int>(ourGame.getTargetedPlayerSpell());
					data << statusInternetCode::IS_MALUS;
					data << "Execute Malus";
					data << ourGame.getMalusNumber();
					addLogs("après ExecuteMalus");
					ourGame.setMalusNumber(0);
					return statusInternetCode::IS_MALUS;
				}
				addLogs("après SetMalus");
			}
			else{
				ourGame.userAction(input);
			}
			// give it to right game
			data << statusInternetCode::SUCCESS_OK;
			return statusInternetCode::SUCCESS_OK;
		}
		if (ourGame.getState() == 1){
			//must return an other statusInternetCode (END_OF_GAME)
		}
	}
	else if (request == "Execute Malus"){
		int malusNumber;
		args >> malusNumber;
		auto idPlayer = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
		auto numPlayer = idPlayer - idOfPlayerTCP.begin();
		Game& ourGame = games[numPlayer];
		ourGame.executeMalus(malusNumber);
		data << statusInternetCode::SUCCESS_OK;
		return statusInternetCode::SUCCESS_OK;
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
			if (games.size() != 1){
				addLogs("avant que le joueur n'attribue son enemi favoris");
				addLogs(std::rand() % (games.size() -1));
				games.back().setTargetedPlayerSpell(std::rand() % (games.size() -1));
				if (games.size() == 2){
					addLogs("client 0 attribue client 1 comme son enemi favoris");
					games[0].setTargetedPlayerSpell(1);
				}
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
