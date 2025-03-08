#pragma once

#include "server.hpp"
#include "game.hpp"
#include <memory>

class ServerGame: public Server{
	std::vector<std::string> playerName;
	std::vector<std::string> observerName;
	std::unordered_map<int, std::shared_ptr<Game>> games; //look up O(1)

	statusInternetCode handleRequest(std::string request, sf::Packet args, sf::Packet& data, int index, sf::TcpSocket* clientSocket) override;

	public:
	ServerGame(int port);
	~ServerGame() override;
};
