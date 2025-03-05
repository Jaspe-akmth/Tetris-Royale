#include "../include/serverGame.hpp"



ServerGame::ServerGame(int port):Server(port){
	std::cout << "Was / am Server Game " << std::endl;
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
	//
		return statusInternetCode::NOT_FOUND;
	}
	return statusInternetCode::NOT_FOUND;
}
