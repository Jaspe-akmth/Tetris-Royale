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

sf::Packet& operator<<(sf::Packet& packet, std::vector<std::string> data){
	int size =static_cast<int>(data.size());//don't like size_t {aka long unsigned int}
	packet << size;
	for(std::string elem:data)
		packet << elem;
	return packet;
}

sf::Packet& operator>>(sf::Packet& packet, std::vector<std::string>& data){
	int size; //don't like size_t {aka long unsigned int}
	packet >> size;
	for(int i = 0; i < size; ++i){
		std::string temp;
		packet >> temp;
		data.push_back(temp);
	}
	return packet;
}

std::ofstream& operator<<(std::ofstream& os, statusInternetCode status){
	os << static_cast<int>(status);
	return os;
}
