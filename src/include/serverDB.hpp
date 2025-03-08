#pragma once

#include <string>
#include <iostream>
#include <vector>

#include "chatManager.hpp"
#include "bdd.hpp"
#include "server.hpp"

class ServerDB:public Server{
	DatabaseManager db = DatabaseManager("database.sqlite3");
	statusInternetCode handleRequest(std::string request, sf::Packet args, sf::Packet& data, int index, sf::TcpSocket* clientSocket) override;
	
	public:
		ServerDB();
		~ServerDB() override;
};
