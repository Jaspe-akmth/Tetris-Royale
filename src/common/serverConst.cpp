#include "../include/serverConst.hpp"
//###sf::Packet##

//statusInternetCode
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

//vector<string>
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
	Logger::add("Operator>>", size);
	Logger::add("Operator>>", std::chrono::system_clock::now());
	for(int i = 0; i < size; ++i){
		std::string temp;
		Logger::add("Operator>>", std::chrono::system_clock::now(), ' ');
		Logger::add("Operator>>", "Start");
		packet >> temp;
		Logger::add("Operator>>", std::chrono::system_clock::now(), ' ');
		Logger::add("Operator>>", "End");
		data.push_back(temp);
	}
	return packet;
}

//vector<int>
sf::Packet& operator<<(sf::Packet& packet, std::vector<int> data){
	int size = static_cast<int>(data.size());
	packet << size;
	for(int elem:data)
		packet << elem;
	return packet;
}
sf::Packet& operator>>(sf::Packet& packet, std::vector<int>& data){
	int size;
	packet >> size;
	for(int i=0; i < size; ++i){
		int temp;
		packet >> temp;
		data.push_back(temp);
	}
	return packet;
}

//vector<Grid>
sf::Packet& operator<<(sf::Packet& packet, std::vector<Grid> data){
	int size = static_cast<int>(data.size());
	packet << size;
	for(Grid grid:data)
		packet << grid;
	return packet;
}
sf::Packet& operator>>(sf::Packet& packet, std::vector<Grid>& data){
	int size;
	packet >> size;
	for(int i=0; i<size; ++i){
		Grid temp;
		packet >> temp;
		data.push_back(temp);
	}
	return packet;
}
//###Ofstream###

//statusInternetCode
std::ofstream& operator<<(std::ofstream& os, statusInternetCode status){
	os << static_cast<int>(status);
	return os;
}
