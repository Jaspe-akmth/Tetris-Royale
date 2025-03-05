#pragma once

#include <string>
#include<SFML/Network.hpp>
#include <iostream>
#include <vector>

#include "chatManager.hpp"
#include "bdd.hpp"
#include "serverTemplate.hpp"

class ServerDB:public Server{
	DatabaseManager db = DatabaseManager("database_name");
	statusInternetCode handleRequest(std::string request, sf::Packet args, std::vector<std::string>& data, int index) override;
	
	public:
		ServerDB();
		~ServerDB() override;
};
