#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <set>
#include <thread>
#include <unordered_map>

#include "bdd.hpp"
#include "server.hpp"
#include "serverGame.hpp"
class RoyalGame;
class ClassicGame;
class EndlessGame;
class DuelGame;

class ServerGameController:public Server{
	std::unordered_map<int, std::thread> threads; //have to use int because thread ar not copyable
	std::set<int> availablePorts;
	std::set<int> occupiedPorts;


	StatusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) override;
	template<typename GameType>
	void launchGameServer(int nbPlayer, std::string typeGame);
	int getPort();
	int allocatePort();
	void letPort(int port);
	bool portIsUsed(int port);
	public:
	ServerGameController();
	~ServerGameController() override;
};
