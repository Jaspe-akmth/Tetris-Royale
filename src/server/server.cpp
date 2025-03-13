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
					addLogs("Server: New client connected");//LOGGER
				} 
				else {
					std::cout<<"Connection refused. Please Reconnect"<< std::endl;
					addLogs("Server : Connection refused. Please Reconnect");//LOGGER
				}
			} 
			else {
				for(size_t i=0 ; i < clients.size(); i++){
					std::string preLogs = "Client " + std::to_string(i) + " : "; //LOGGER
					if (selector.isReady(*clients[i])) {
						sf::Packet receivedPacket;
						receivedPacket.clear();
						//std::cout<<"into the server" << std::endl;
						//addLogs(preLogs + "into the server"); //LOGGER
						if (clients[i]->receive(receivedPacket) == sf::Socket::Done){
							std::string request;
							receivedPacket >> request;
							addLogs("Client " + std::to_string(i) + " : " + request);//LOGGER
							sf::Packet data;
							data.clear();
							StatusInternetCode status = handleRequest(request, receivedPacket, data, i);  //TODO
							addLogs(preLogs, ' ');
							addLogs(status);
							if (status == StatusInternetCode::IS_MALUS){
								std::cout << "rentrer dans isMalus" << std::endl;
								int targetedPlayerSpell;
								data >> targetedPlayerSpell;
								std::cout << targetedPlayerSpell << std::endl;
								clients[targetedPlayerSpell] -> send(data); 
							}
							//addLogs("envoie les données");
							addLogs("a envoyé au client côté serveur alors qu'il ne pouvait pas!");
							clients[i]->send(data);
						}
						else if(clients[i] -> receive(receivedPacket) == sf::Socket::Disconnected){
							disconnected(i);
							std::cout << preLogs <<"Client disconnected" << std::endl; //LOGGER
							addLogs(preLogs + "Client disconnected!"); //LOGGER
						}
					}
				}
			}
		}
	}
	return 0;
}


bool Server::initListener(){
	addLogs("Trying port: " + std::to_string(port));
	std::cout << "Trying port " << port << std::endl;
	if (listener.listen(port) != sf::Socket::Done) {
		addLogs("Failed port: " + std::to_string(port));
		std::cout << "Error binding to port " << port << std::endl;
		return false;
	}
	addLogs("Success port: " + std::to_string(port));
	std::cout << "Server is listening on port " << port << std::endl;

	selector.add(listener);
	return true;
}

void Server::disconnected(size_t index){
	selector.remove(*clients[index]);
	delete clients[index];
	clients.erase(clients.begin() + index);
}

Server::Server(int port):port(port){
	Logger::reset("Server" + std::to_string(port));
}

Server::~Server(){
	listener.close();
	for(size_t i = 0; i < clients.size(); ++i)
		disconnected(i);
	addLogs("Closing Server " + std::to_string(port));
}

