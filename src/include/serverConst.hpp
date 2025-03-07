#pragma once
#include "SFML/Network.hpp"
#include <fstream>

constexpr int DB_SERVER_PORT = 5000;
constexpr int GAME_CTRL_PORT = 5001;
constexpr int MAX_PORT = 8080;

enum class statusInternetCode: int {
	SUCCESS_OK = 200,
	CREATED = 201,
	BAD_REQUEST = 400,
	NOT_FOUND = 404,
	INTERNAL_ERROR = 500,
	LAUNCH = 202
};


sf::Packet& operator<<(sf::Packet& packet, statusInternetCode status);
sf::Packet& operator>>(sf::Packet& packet, statusInternetCode& status);
std::ofstream& operator<<(std::ofstream& os, statusInternetCode status);
