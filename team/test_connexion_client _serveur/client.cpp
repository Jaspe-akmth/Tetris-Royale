#include <SFML/Network.hpp>
#include <iostream>
#include <iostream>
#include <string>
#include <SFML/Network.hpp>

char buffer[2000];
std::size_t byteReceived;

int main(){
 	sf::IpAddress ip = sf::IpAddress::getLocalAddress();
	std::cout << "I'm the client" << std::endl;
	sf::TcpSocket socket;
	sf::Socket::Status status = socket.connect(ip, 2000);
	if (status != sf::Socket::Status::Done)
	{
		std::cout << "Connecté" << std::endl;	
	}
	
	std::string text = "This is a send message";
	
	socket.send(text.c_str(), text.length() + 1);
	socket.receive(buffer, sizeof(buffer), byteReceived);
	

	std::cout << buffer << std::endl;
	return 0;
}