#include "../include/serverGameController.hpp"

ServerGameController::ServerGameController():Server(GAME_CTRL_PORT){
	addLogs("### ServerGameController ##");
	for (int port = GAME_CTRL_PORT + 1; port <= MAX_PORT; ++port) {
		availablePorts.insert(port);
	}
}

int ServerGameController::allocatePort(){
	int temp = *availablePorts.begin();
	availablePorts.erase(temp);
	occupiedPorts.insert(temp);
	return temp;
}

void ServerGameController::letPort(int port){
	// check asyn cand future to know if a thread is in zombi mode
	if(portIsUsed(port)){
		occupiedPorts.erase(port);
		availablePorts.insert(port);
	}
}

bool ServerGameController::portIsUsed(int port){
	return occupiedPorts.find(port) != occupiedPorts.end();
}

int ServerGameController::getPort(){return *availablePorts.begin();}

statusInternetCode ServerGameController::handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index){
	if (request == "New Game") {
		/*Décharger*/
		//Type dans packet
		addLogs("in handle request "+  std::to_string(index));
		int nbPlayer;
		std::string typeGame;
		args >> nbPlayer;
		args >> typeGame;
		addLogs(typeGame);
		addLogs(nbPlayer);
		if(typeGame == "Royal"){
			std::thread gameServer([&, nbPlayer, typeGame]{launchGameServer<RoyalCompetitionGame>(nbPlayer, typeGame);});
			gameServer.detach();
		}
		else if(typeGame == "Classic"){
			std::thread gameServer([&, nbPlayer, typeGame]{launchGameServer<ClassicGame>(nbPlayer, typeGame );});
			gameServer.detach();
		}
		else if(typeGame == "Duel"){
			std::thread gameServer([&, nbPlayer, typeGame]{launchGameServer<DuelGame>(nbPlayer, typeGame);});
			gameServer.detach();
		}
		else if(typeGame == "Endless"){
			std::thread gameServer([&, nbPlayer, typeGame]{launchGameServer<EndlessGame>(nbPlayer, typeGame);});
			gameServer.detach();
		}
		else{
			data << statusInternetCode::BAD_REQUEST;
			return statusInternetCode::BAD_REQUEST;
		}
		data << statusInternetCode::SUCCESS_OK;
		data << getPort();
		addLogs("in handle request "+  std::to_string(index));
		data << static_cast<int>(index);
		return statusInternetCode::SUCCESS_OK;
	} 
	else if (request == "Join Game") {
		int checkPort;
		args >> checkPort;
		if(threads.count(checkPort)){
			data << statusInternetCode::SUCCESS_OK;
			data << checkPort;
			return statusInternetCode::SUCCESS_OK;
		}
		else{
			data << statusInternetCode::BAD_REQUEST;
			return statusInternetCode::BAD_REQUEST;
		}
	}
	data << statusInternetCode::NOT_FOUND;
	return statusInternetCode::NOT_FOUND;
}

template <typename GameType>
void ServerGameController::launchGameServer(int nbPlayer, std::string typeGame){
	int port = getPort();
	addLogs(nbPlayer);
	addLogs(typeGame);
	threads[port] = std::thread([&, nbPlayer, typeGame]{ServerGame<GameType>(allocatePort(), nbPlayer, typeGame).main();});
	threads[port].join();
}


ServerGameController::~ServerGameController(){
	for (auto& pair : threads) {
		if (pair.second.joinable()) {
			pair.second.join();
		}
	}
}
