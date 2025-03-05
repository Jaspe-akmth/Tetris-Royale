#pragma once

#include "server.hpp"
#include "game.hpp"
#include <memory>

class ServerGame: public Server{
	std::vector<std::string> playerName;
	std::unordered_map<int, std::shared_ptr<Game>> games; //look up O(1)

	statusInternetCode handleRequest(std::string request, sf::Packet args, std::vector<std::string>& data, int index) override;

	public:
	ServerGame(int port);
	~ServerGame() override;
};
