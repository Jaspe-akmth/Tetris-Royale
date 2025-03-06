#pragma once
#include "serverConst.hpp"
#include <SFML/Network.hpp>
#include "logger.hpp"
#include <chrono>
#include <iostream>
#include <string>

class Server{
	sf::TcpListener listener;
	std::vector<sf::TcpSocket*> clients;
	sf::SocketSelector selector;
	int port;


	virtual bool initListener() final;
	virtual statusInternetCode handleRequest(std::string request, sf::Packet args, std::vector<std::string>& data, int index) = 0;
	public:
	Server(int port);
	virtual ~Server();
	virtual int main() final;
	template <typename T>
	void addLogs(const T& data, const char end='\n');
	virtual int getServerPort() final{return port;}
	virtual void setServerPort(int newPort) final{port=newPort;}
};
