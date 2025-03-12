#pragma once
#include <SFML/Network.hpp>
#include <fstream>
#include "logger.hpp"
#include "grid.hpp"
#include <typeinfo>
#include <chrono> //TEST
constexpr int DB_SERVER_PORT = 5000;
constexpr int GAME_CTRL_PORT = 5001;
constexpr int MAX_PORT = 8080;

enum class statusInternetCode: int {
	SUCCESS_OK = 200,
	CREATED = 201,
	BAD_REQUEST = 400,
	NOT_FOUND = 404,
	INTERNAL_ERROR = 500,
	LAUNCH = 202,
	END_OF_GAME= 1000,
	IS_MALUS = 600
};


sf::Packet& operator<<(sf::Packet& packet, statusInternetCode status);
sf::Packet& operator>>(sf::Packet& packet, statusInternetCode& status);

//sf::Packet& operator<<(sf::Packet& packet, std::vector<std::string> data);
//sf::Packet& operator>>(sf::Packet& packet, std::vector<std::string>& data);

//sf::Packet& operator<<(sf::Packet& packet, std::vector<int> data);
//sf::Packet& operator>>(sf::Packet& packet, std::vector<int>& data);

//sf::Packet& operator<<(sf::Packet& packet, std::vector<Grid> data);
//sf::Packet& operator>>(sf::Packet& packet, std::vector<Grid>& data);

template <typename T>
sf::Packet& operator<<(sf::Packet& packet, std::vector<T>& data){
	//Logger::add("Operator<<",data.size());
	int size = static_cast<int>(data.size());//don't like size_t {aka long unsigned int}
	packet << size;
	//Logger::add("Operator<<", size);
	//Logger::add("Operator<<", std::chrono::system_clock::now(), ' ');
	//Logger::add("Operator<<", (typeid(T)).name());
	for(T& elem:data){
		//Logger::add("Operator<<", elem);
		packet << elem;
	}
	return packet;
}

template <typename T>
sf::Packet& operator>>(sf::Packet& packet, std::vector<T>& data){
	int size; //don't like size_t {aka long unsigned int}
	packet >> size;
	//Logger::add("Operator>>", std::chrono::system_clock::now(), ' ');
	//Logger::add("Operator>>", (typeid(T)).name());
	for(int i = 0; i < size; ++i){
		T temp;
		packet >> temp;
		//Logger::add("Operator>>", std::chrono::system_clock::now(), ' ');
		//Logger::add("Operator>>", temp);
		data.push_back(temp);
	}
	return packet;
}

std::ofstream& operator<<(std::ofstream& os, statusInternetCode status);

