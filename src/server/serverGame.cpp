#include "../include/serverGame.hpp"



ServerGame::ServerGame(int gamePort):Server(gamePort){
	addLogs("### GameServer ###");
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
	else if (request == "Get MatchMaking"){
		data << statusInternetCode::SUCCESS_OK;
		return statusInternetCode::SUCCESS_OK;
	}
	else if (request == "Launch"){
		if (index == 0){
			data << statusInternetCode::LAUNCH;
			return statusInternetCode::LAUNCH;
		} 
	}
	data << statusInternetCode::NOT_FOUND;
	return statusInternetCode::NOT_FOUND;
}
