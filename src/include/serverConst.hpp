#pragma once
#include "gameConst.hpp"
#include <SFML/Network.hpp>
#include <fstream>
#include "logger.hpp"
#include "grid.hpp"
#include <typeinfo>
#include <chrono> //TEST


constexpr int DB_SERVER_PORT = 5000;
constexpr int GAME_CTRL_PORT = 5001;
constexpr int MAX_PORT = 8080;

enum class StatusInternetCode: int {
	//Should be in Pascal Case ie: GameMode, WordWord
	SUCCESS_OK = 200,
	CREATED = 201,
	BAD_REQUEST = 400,
	NOT_FOUND = 404,
	INTERNAL_ERROR = 500,
	LAUNCH = 202,
	END_OF_GAME= 1000, //will probably be removed
	IS_MALUS = 600 //will probably be removed
};

enum class TypeGameId: int{
	Endless,
	Duel,
	Royal,
	Classic
};

sf::Packet& operator<<(sf::Packet& packet, StatusInternetCode status);
sf::Packet& operator>>(sf::Packet& packet, StatusInternetCode& status);

sf::Packet& operator<<(sf::Packet& packet, Power power);
sf::Packet& operator>>(sf::Packet& packet, Power& power);

sf::Packet& operator<<(sf::Packet& packet, TypeGameId typeGameId);
sf::Packet& operator>>(sf::Packet& packet, TypeGameId& typeGameId);

template <typename T>
sf::Packet& operator<<(sf::Packet& packet, std::vector<T>& data){
	int size = static_cast<int>(data.size());//don't like size_t {aka long unsigned int}
	Logger::add("Operator<<", size);
	packet << size;
	for(T& elem:data){
		Logger::add("Operator<<", elem);
		packet << elem;
	}
	return packet;
}

template <typename T>
sf::Packet& operator>>(sf::Packet& packet, std::vector<T>& data){
	int size; //don't like size_t {aka long unsigned int}
	packet >> size;
	Logger::add("Operator>>", size);
	for(int i = 0; i < size; ++i){
		T temp;
		packet >> temp;
		Logger::add("Operator>>", temp);
		data.push_back(temp);
	}
	return packet;
}

std::ofstream& operator<<(std::ofstream& os, StatusInternetCode status);

