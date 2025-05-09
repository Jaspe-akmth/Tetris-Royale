#include <SFML/Network.hpp>
#include <iostream>
#include <string>

char buffer[2000];
std::size_t byteReceived;

int main(){
	std::cout << "I'm the client" << std::endl;
	sf::TcpSocket socket;
	sf::Socket::Status status = socket.connect("127.0.0.1", 5000);
	if (status != sf::Socket::Done) {
        std::cout << "Failed to connect to server" << std::endl;
        return -1;
    }
    std::cout << "Connected to server" << std::endl;
	std::string text;
    while (true) {
        std::cout << "Enter message to send: ";
        std::getline(std::cin, text);

        if (text == "exit") {
            break;
        }

        socket.send(text.c_str(), text.length() + 1);
        socket.receive(buffer, sizeof(buffer), byteReceived);

        std::cout << "Received from server: " << buffer << std::endl;
    }
}