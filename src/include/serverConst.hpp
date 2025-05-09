<<<<<<< HEAD
#pragma once
#include "gameConst.hpp"
#include <SFML/Network.hpp>
#include <fstream>
#include "logger.hpp"
#include "grid.hpp"
#include <typeinfo>
#include <chrono>

/**
 * @file serverConst.hpp
 * @brief Contains constants, enums, and utility functions for server operations.
 */

constexpr int DB_SERVER_PORT = 5000; /**< The port number for the database server. */
constexpr int GAME_CTRL_PORT = 5001; /**< The port number for the game controller server. */
constexpr int MAX_PORT = 8080; /**< The maximum port number allowed. */

/**
 * @enum StatusInternetCode
 * @brief Represents various status codes for server responses.
 */
enum class StatusInternetCode : int {
    SUCCESS_OK = 200, /**< Request was successful. */
    CREATED = 201, /**< Resource was successfully created. */
    BAD_REQUEST = 400, /**< The request was malformed or invalid. */
    NOT_FOUND = 404, /**< The requested resource was not found. */
    INTERNAL_ERROR = 500, /**< An internal server error occurred. */
    LAUNCH = 202, /**< Indicates the launch of a process. */
    END_OF_GAME = 1000, /**< Indicates the end of a game (may be removed). */
    IS_MALUS = 600 /**< Indicates a malus effect (may be removed). */
};

/**
 * @enum TypeGameId
 * @brief Represents different game modes.
 */
enum class TypeGameId : int {
    Endless, /**< Endless game mode. */
    Duel, /**< Duel game mode. */
    Royal, /**< Royal competition game mode. */
    Classic /**< Classic game mode. */
};

/**
 * @brief Serializes a `StatusInternetCode` into an SFML packet.
 * 
 * @param packet The packet to serialize into.
 * @param status The status code to serialize.
 * @return The modified packet.
 */
sf::Packet& operator<<(sf::Packet& packet, StatusInternetCode status);

/**
 * @brief Deserializes a `StatusInternetCode` from an SFML packet.
 * 
 * @param packet The packet to deserialize from.
 * @param status The status code to populate.
 * @return The modified packet.
 */
sf::Packet& operator>>(sf::Packet& packet, StatusInternetCode& status);

/**
 * @brief Serializes a `Power` into an SFML packet.
 * 
 * @param packet The packet to serialize into.
 * @param power The power to serialize.
 * @return The modified packet.
 */
sf::Packet& operator<<(sf::Packet& packet, Power power);

/**
 * @brief Deserializes a `Power` from an SFML packet.
 * 
 * @param packet The packet to deserialize from.
 * @param power The power to populate.
 * @return The modified packet.
 */
sf::Packet& operator>>(sf::Packet& packet, Power& power);

/**
 * @brief Serializes a `TypeGameId` into an SFML packet.
 * 
 * @param packet The packet to serialize into.
 * @param typeGameId The game type ID to serialize.
 * @return The modified packet.
 */
sf::Packet& operator<<(sf::Packet& packet, TypeGameId typeGameId);

/**
 * @brief Deserializes a `TypeGameId` from an SFML packet.
 * 
 * @param packet The packet to deserialize from.
 * @param typeGameId The game type ID to populate.
 * @return The modified packet.
 */
sf::Packet& operator>>(sf::Packet& packet, TypeGameId& typeGameId);

/**
 * @brief Serializes a vector into an SFML packet.
 * 
 * @tparam T The type of elements in the vector.
 * @param packet The packet to serialize into.
 * @param data The vector to serialize.
 * @return The modified packet.
 */
template <typename T>
sf::Packet& operator<<(sf::Packet& packet, std::vector<T>& data) {
    int size = static_cast<int>(data.size()); // Avoid using size_t for consistency.
    Logger::add("Operator<<", size);
    packet << size;
    for (T& elem : data) {
        Logger::add("Operator<<", elem);
        packet << elem;
    }
    return packet;
}

/**
 * @brief Deserializes a vector from an SFML packet.
 * 
 * @tparam T The type of elements in the vector.
 * @param packet The packet to deserialize from.
 * @param data The vector to populate.
 * @return The modified packet.
 */
template <typename T>
sf::Packet& operator>>(sf::Packet& packet, std::vector<T>& data) {
    int size; // Avoid using size_t for consistency.
    packet >> size;
    Logger::add("Operator>>", size);
    for (int i = 0; i < size; ++i) {
        T temp;
        packet >> temp;
        Logger::add("Operator>>", temp);
        data.push_back(temp);
    }
    return packet;
}

/**
 * @brief Serializes a `StatusInternetCode` into an output file stream.
 * 
 * @param os The output file stream.
 * @param status The status code to serialize.
 * @return The modified output file stream.
 */
std::ofstream& operator<<(std::ofstream& os, StatusInternetCode status);
=======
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

>>>>>>> main
