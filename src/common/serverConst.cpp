#include "../include/serverConst.hpp"
//###sf::Packet##

//StatusInternetCode
sf::Packet& operator<<(sf::Packet& packet, StatusInternetCode status){
	packet << static_cast<int>(status);
	return packet;
}

sf::Packet& operator>>(sf::Packet& packet, StatusInternetCode& status){
	int temp;
	packet >> temp;
	status = static_cast<StatusInternetCode>(temp);
	return packet;
}

//Power
sf::Packet& operator<<(sf::Packet& packet, Power power){
	packet << static_cast<int>(power);
	return packet;
}

sf::Packet& operator>>(sf::Packet& packet, Power& power){
	int temp;
	packet >> temp;
	power = static_cast<Power>(temp);
	return packet;
}

sf::Packet& operator<<(sf::Packet& packet, TypeGameId typeGameId){
	packet << static_cast<int>(typeGameId);
	return packet;
}

sf::Packet& operator>>(sf::Packet& packet, TypeGameId& typeGameId){
	int temp;
	packet >> temp;
	typeGameId = static_cast<TypeGameId>(temp);
	return packet;
}
//###Ofstream###

//StatusInternetCode
std::ofstream& operator<<(std::ofstream& os, StatusInternetCode status){
	os << static_cast<int>(status);
	return os;
}




