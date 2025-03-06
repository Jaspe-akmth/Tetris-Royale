#include "../include/server.hpp"

int Server::main(){
	if(!initListener())
		return 0;
	while (true) {
		if (selector.wait()){
			if (selector.isReady(listener)){
				sf::TcpSocket* client = new sf::TcpSocket;
				if (listener.accept(*client) == sf::Socket::Done) {
					std::cout << "New client connected" << std::endl;
					clients.push_back(client);
					selector.add(*client);
					addLogs("New client connected");
				} 
				else {
					std::cout<<"Connection refused. Please Reconnect"<< std::endl;
					addLogs("Connection refused. Please Reconnect");
				}
			} 
			else {
				for(size_t i=0 ; i < clients.size(); i++){
					std::string preLogs = "Client " + std::to_string(i) + " : ";
					if (selector.isReady(*clients[i])) {
						sf::Packet receivedPacket;
						std::cout<<"into the server" << std::endl;
						addLogs(preLogs + "into the server");
						if (clients[i]->receive(receivedPacket) == sf::Socket::Done){
							std::string request;
							receivedPacket >> request;
							addLogs(preLogs + request);
							std::vector<std::string> data;
							statusInternetCode status = handleRequest(request, receivedPacket, data, i);  //TODO
							receivedPacket.clear();
							receivedPacket << static_cast<int>(status); 
							for (size_t j = 0; j < data.size(); j++){
								receivedPacket << data[j];
								addLogs(preLogs + data[j]);
							}
							clients[i]->send(receivedPacket);
						}
						else if(clients[i] -> receive(receivedPacket) == sf::Socket::Disconnected){
							selector.remove(*clients[i]);
							delete clients[i];
							clients.erase(clients.begin() + i);
							std::cout<<"Client disconnected" << std::endl;
							addLogs(preLogs + "Client disconnected!");
						}
					}
				}
			}
		}
	}

	//for (auto client : clients) {
	//	delete client;
	//}

	return 0;
}


bool Server::initListener(){
	Logger::add("Server" + std::to_string(port), "Trying port: " + std::to_string(port));
	std::cout << "Trying port " << port << std::endl;
	if (listener.listen(port) != sf::Socket::Done) {
		Logger::add("Server" + std::to_string(port), "Failed port: " + std::to_string(port));
		std::cout << "Error binding to port " << port << std::endl;
		return false;
	}
	Logger::add("Server" + std::to_string(port), "Success port: " + std::to_string(port));
	std::cout << "Server is listening on port " << port << std::endl;

	selector.add(listener);
	return true;
}


Server::Server(int port):port(port){
	Logger::reset("Server" + std::to_string(port));
}

template <typename T>
void Server::addLogs(const T &data, const char end){
	Logger::add("Server" + std::to_string(port), std::chrono::system_clock::now(), ' ');
	Logger::add("Server" + std::to_string(port), data, end);
}

Server::~Server(){listener.close();}

