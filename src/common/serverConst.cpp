#include "../include/serverConst.hpp"


sf::Packet& operator<<(sf::Packet& packet, statusInternetCode status){
	packet << static_cast<int>(status);
	return packet;
}
sf::Packet& operator>>(sf::Packet& packet, statusInternetCode& status){
	int temp;
	packet >> temp;
	status = static_cast<statusInternetCode>(temp);
	return packet;
}

std::ofstream& operator<<(std::ofstream& os, statusInternetCode status){
	os << static_cast<int>(status);
	return os;
}
