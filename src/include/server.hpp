#pragma once
#include "serverConst.hpp"
#include <SFML/Network.hpp>
#include "logger.hpp"
#include <chrono>
#include <iostream>
#include <string>
#include <variant>

class Server{
	sf::TcpListener listener;
	std::vector<sf::TcpSocket*> clients;
	sf::SocketSelector selector;
	int port;

	virtual bool initListener() final;
	virtual statusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) = 0;
	public:
	Server(int port);
	virtual ~Server();
	virtual int main() final;
	virtual void disconnected(size_t index);
	void deleteClients(size_t index){delete(clients[index]); clients.erase(clients.begin() + index);}
	void deleteSelector(size_t index){selector.remove(*clients[index]);}
	template <typename T>
	void addLogs(const T& data, const char end='\n'){
		Logger::add("Server" + std::to_string(port), std::chrono::system_clock::now(), ' ');
		Logger::add("Server" + std::to_string(port), data, end);
	}

	virtual int getServerPort() final{return port;}
	virtual void setServerPort(int newPort) final{port=newPort;}

};
