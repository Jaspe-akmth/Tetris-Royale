#pragma once

#include <string>
#include <iostream>
#include <vector>

#include "chatManager.hpp"
#include "bdd.hpp"
#include "server.hpp"

class ServerDB:public Server{
	DatabaseManager db = DatabaseManager("database.sqlite3");
	StatusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) override;
	
	public:
		ServerDB();
		~ServerDB() override;
};
