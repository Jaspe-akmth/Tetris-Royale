#include "../include/serverGameController.hpp"

ServerGameController::ServerGameController():Server(GAME_CTRL_PORT){
	for (int port = GAME_CTRL_PORT + 1; port <= MAX_PORT; ++port) {
		availablePorts.insert(port);
	}
	Logger::reset("ServerGameController");
}

int ServerGameController::getPort(){
	int temp = *availablePorts.begin();
	availablePorts.erase(temp);
	Logger::add("ServerGameController","Returning port :", ' ');
	Logger::add("ServerGameController",temp);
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

statusInternetCode ServerGameController::handleRequest(std::string request, sf::Packet args, std::vector<std::string>& data, int index){
	index++; //TEST to get rid of warning
	if (request == "New Game") {
		/*Décharger*/
		int portGame = launchGameServer();
		data.push_back(std::to_string(portGame));
		return statusInternetCode::SUCCESS_OK;
	} 
	else if (request == "Join Game") {
		int checkPort;
		args >> checkPort;
		if(threads.count(checkPort))
			return statusInternetCode::SUCCESS_OK;
		else
			return statusInternetCode::BAD_REQUEST;
	} 
	return statusInternetCode::NOT_FOUND;
}


int ServerGameController::launchGameServer(){
	int nextPort = getPort();
	ServerGame serverGame(nextPort);
	threads[nextPort] = std::thread([&serverGame]{serverGame.main();});
	return nextPort;
}


ServerGameController::~ServerGameController(){
	for (auto& pair : threads) {
        if (pair.second.joinable()) {
            pair.second.join();
        }
    }
}
