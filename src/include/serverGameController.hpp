#pragma once

#include <string>
#include<SFML/Network.hpp>
#include <iostream>
#include <vector>
#include <set>
#include <thread>

#include "chatManager.hpp"
#include "bdd.hpp"
#include "server.hpp"
#include "serverGame.hpp"

class ServerGameController:public Server{
	std::unordered_map<int, std::thread> threads; //have to use int because thread ar not copyable
	std::set<int> availablePorts;
	std::set<int> occupiedPorts;

	statusInternetCode handleRequest(std::string request, sf::Packet, std::vector<std::string>& data, int index) override;
	void launchGameServer();
	int getPort();
	int allocatePort();
	void letPort(int port);
	bool portIsUsed(int port);
	public:
	ServerGameController();
	~ServerGameController() override;
};
