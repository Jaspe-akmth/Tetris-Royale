#include "../include/serverGame.hpp"

template<typename TypeGame>
ServerGame<TypeGame>::ServerGame(int gamePort, size_t nbPlayer, std::string typeGame): Server(gamePort), typeGame(typeGame), maxNbPlayer(nbPlayer){
	addLogs("### GameServer ###");
}

template<typename TypeGame>
ServerGame<TypeGame>::~ServerGame(){}



template<typename TypeGame>
StatusInternetCode ServerGame<TypeGame>::handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index){
	if(request == "Give input"){
		int input;
		args >> input;
		auto idPlayer = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
		int numPlayer = idPlayer - idOfPlayerTCP.begin(); //If error compil switch int -> auto
		games[numPlayer].userAction(input);
		// give it to right game
		Power power;
		addLogs("Client 1 visé par" + std::to_string(games[numPlayer].getMalusNumber()));
		games[games[numPlayer].getTargetedPlayerSpell()].executePower(power, games[numPlayer].getMalusNumber());
		games[numPlayer].setMalusNumber(0);
		if (games[numPlayer].getState() == 1){
			data << StatusInternetCode::END_OF_GAME;
		}
		else{
			data << StatusInternetCode::SUCCESS_OK;
		} 
		addLogs("quitte Give input");
		return StatusInternetCode::SUCCESS_OK;
	}
	else if (request == "Execute Power"){
		Power power;
		args >> power;
		auto idPlayer = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
		auto numPlayer = idPlayer - idOfPlayerTCP.begin();
		games[numPlayer].executePower(power, 0);//Should check signature TODO
		data << StatusInternetCode::SUCCESS_OK;
		return StatusInternetCode::SUCCESS_OK;
	}
	else if (request == "Get Matchmaking"){
		if (gameLaunched){
			return launch(data, index);
		}
		data << StatusInternetCode::SUCCESS_OK;
		data << playerName << observerName;
		addLogs("Data in playerName :");
		for(std::string elem:playerName)
			addLogs("    " + elem);
		addLogs("Data in observerName :");
		for(std::string elem:observerName)
			addLogs("    " + elem);
		return StatusInternetCode::SUCCESS_OK;
	}
	else if (request == "Launch"){
		return launch(data, index);
	}
	else if(request == "Be Player"){
		std::string name;
		args >> name;
		data << StatusInternetCode::SUCCESS_OK;
		if(playerName.size() + 1 <= maxNbPlayer)
		{
			playerName.push_back(name);
			games.push_back(TypeGame());
			 //Good idea check implementation due to changes
			if (games.size() != 1){
				games.back().setTargetedPlayerSpell(std::rand() % (games.size() -1));
				if (games.size() == 2){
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
		return StatusInternetCode::SUCCESS_OK;
	}
	else if(request == "Be Observer"){
		std::string name;
		args >> name;
		observerName.push_back(name);
		data << StatusInternetCode::SUCCESS_OK;
		return StatusInternetCode::SUCCESS_OK;
	}
	else if(request == "Get Game"){
		std::vector<Grid> grids;
		std::vector<int> combos, scores;
		getGameData(grids, combos, scores);
		addLogs("Taille Grids :", ' ');
		addLogs(grids.size());
		addLogs("Taille Combos :", ' ');
		addLogs(combos.size());
		addLogs("Taille Scores :", ' ');
		addLogs(scores.size());
		addLogs("est ce là que tu foire?");
		data << StatusInternetCode::SUCCESS_OK << grids << combos << scores;
		return StatusInternetCode::SUCCESS_OK;
	}
	data << StatusInternetCode::NOT_FOUND;
	return StatusInternetCode::NOT_FOUND;
}

template<typename TypeGame>
void ServerGame<TypeGame>::getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores){
	int i = 0;
	for(TypeGame& game:games){
		addLogs(i++);
		grids.push_back(game.getGrid());
		combos.push_back(game.getPlayer().combo); //tocheck the necessity of getPlayer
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
StatusInternetCode ServerGame<TypeGame>::launch(sf::Packet& data, size_t index){
	if (gameLaunched || (!idOfPlayerTCP.empty()  && index == idOfPlayerTCP[0])){
		auto temp = std::find(idOfPlayerTCP.begin(), idOfPlayerTCP.end(), index);
		int idPlayer;
		if(temp != idOfPlayerTCP.end())
			 idPlayer = temp - idOfPlayerTCP.begin();
		else 
			idPlayer = -1;
		data << StatusInternetCode::LAUNCH << idPlayer; //BUG if connection is Player, observer, player
		gameLaunched = true;
		return StatusInternetCode::LAUNCH;
	} 
	return StatusInternetCode::BAD_REQUEST;
}
