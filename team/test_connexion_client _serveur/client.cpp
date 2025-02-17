#include <SFML/Network.hpp>
#include <iostream>
#include <iostream>
#include <string>
#include <SFML/Network.hpp>

char buffer[2000];
std::size_t byteReceived;

int main(){
	std::cout << "I'm the client" << std::endl;
	sf::TcpSocket socket;
	sf::Socket::Status status = socket.connect("127.0.0.1", 6000);
	if (status != sf::Socket::Status::Done)
	{
		std::cout << "Connecté" << std::endl;	
	}
	
	while(true){
		std::string text;
		std::cin >> text;
		socket.send(text.c_str(), text.size() + 1);
		socket.receive(buffer, sizeof(buffer), byteReceived);	
	}
	
	std::cout << buffer << std::endl;
	return 0;
}