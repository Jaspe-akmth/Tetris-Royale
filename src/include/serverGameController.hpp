#pragma once

#include <string>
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

	statusInternetCode handleRequest(std::string request, sf::Packet, sf::Packet& data, int index, sf::TcpSocket* clientSocket) override;
	void launchGameServer();
	int getPort();
	int allocatePort();
	void letPort(int port);
	bool portIsUsed(int port);
	public:
	ServerGameController();
	~ServerGameController() override;
};
