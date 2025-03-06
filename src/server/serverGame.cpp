#include "../include/serverGame.hpp"



ServerGame::ServerGame(int gamePort):Server(gamePort){
	Logger::reset("GameServer" + std::to_string(Server::getServerPort()));
	Logger::add("GameServer" + std::to_string(Server::getServerPort()), "Port = " + std::to_string(Server::getServerPort()));
}

ServerGame::~ServerGame(){}



statusInternetCode ServerGame::handleRequest(std::string request, sf::Packet args, std::vector<std::string>& data, int index){
	if(request == "Give input"){
		int input;
		args >> input;
		games[index]->userAction(input);
		// give it to right game
		return statusInternetCode::SUCCESS_OK;
	}
	else if (request == "Get MatchMaking"){
		
		return statusInternetCode::NOT_FOUND;
	}

	else if (request == "Launch"){
		if (index == 0){
			return statusInternetCode::LAUNCH;
		} 
	}
	return statusInternetCode::NOT_FOUND;
}
