#include "../include/serverGame.hpp"



ServerGame::ServerGame(int gamePort):Server(gamePort){
	addLogs("### GameServer ###");
}

ServerGame::~ServerGame(){}



statusInternetCode ServerGame::handleRequest(std::string request, sf::Packet args, sf::Packet& data, int index, sf::TcpSocket* clientSocket){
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
	data << statusInternetCode::NOT_FOUND;
	return statusInternetCode::NOT_FOUND;
}
