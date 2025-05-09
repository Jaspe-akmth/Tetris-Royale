#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <set>
#include <thread>
#include <unordered_map>

#include "bdd.hpp"
#include "server.hpp"
#include "serverGame.hpp"
class RoyalGame;
class ClassicGame;
class EndlessGame;
class DuelGame;

/**
 * @class ServerGameController
 * @brief Manages game servers and handles client requests for game sessions.
 * 
 * This class extends the `Server` class and provides functionality for launching and managing
 * game servers, allocating ports, and handling game-related client requests.
 */
class ServerGameController : public Server {
    private:
        /**
         * @brief A map of ports to threads managing game servers.
         * 
         * Threads are not copyable, so the map uses integers as keys.
         */
        std::unordered_map<int, std::thread> threads;

        /**
         * @brief A set of available ports for launching game servers.
         */
        std::set<int> availablePorts;

        /**
         * @brief A set of ports currently occupied by game servers.
         */
        std::set<int> occupiedPorts;

        /**
         * @brief Handles a client request related to game server operations.
         * 
         * This function processes specific client requests, such as launching a game server.
         * 
         * @param request The request string from the client.
         * @param args The packet containing additional arguments for the request.
         * @param data The packet to store the response data.
         * @param index The index of the client in the `clients` vector.
         * @return A status code indicating the result of the request handling.
         */
        StatusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) override;

        /**
         * @brief Launches a game server for a specific game type.
         * 
         * @tparam GameType The type of game to launch.
         * @param nbPlayer The number of players for the game.
         * @param typeGame The type of the game as a string.
         */
        template<typename GameType>
        void launchGameServer(int nbPlayer, std::string typeGame);

        /**
         * @brief Gets an available port for launching a game server.
         * 
         * @return The allocated port number.
         */
        int getPort();

        /**
         * @brief Allocates a port for a game server.
         * 
         * @return The allocated port number.
         */
        int allocatePort();

        /**
         * @brief Releases a previously allocated port.
         * 
         * @param port The port number to release.
         */
        void letPort(int port);

        /**
         * @brief Checks if a port is currently in use.
         * 
         * @param port The port number to check.
         * @return True if the port is in use, false otherwise.
         */
        bool portIsUsed(int port);

    public:
        /**
         * @brief Constructs a ServerGameController object.
         */
        ServerGameController();

        /**
         * @brief Destructor for the ServerGameController class.
         */
        ~ServerGameController() override;
};
