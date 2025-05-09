<<<<<<< HEAD
#pragma once

#include "server.hpp"
#include "endlessGame.hpp"
#include "duelGame.hpp"
#include "classicGame.hpp"
#include "royaleCompetitionGame.hpp"
#include "game.hpp"
#include <memory>
#include <algorithm>
#include <typeinfo>
#include <string>

/**
 * @class ServerGame
 * @brief Represents a game server that manages a specific game type.
 * 
 * This class extends the `Server` class and provides functionality for managing
 * game sessions, handling player connections, and processing game-related requests.
 * It is templated to support different game types.
 * 
 * @tparam TypeGame The type of game managed by the server.
 */
template<typename TypeGame>
class ServerGame : public Server {
    private:
        std::string typeGame; /**< The type of the game as a string. */
        std::vector<std::string> playerName; /**< A vector of player names. */
        std::vector<size_t> idOfPlayerTCP; /**< A vector of player TCP IDs. */
        std::vector<std::string> observerName; /**< A vector of observer names. */

        std::vector<TypeGame> games; /**< A vector of game instances. */
        size_t maxNbPlayer; /**< The maximum number of players allowed. */
        bool gameLaunched = false; /**< Indicates whether the game has been launched. */
        size_t indexFirstPlayerConnected = -1; /**< Index of the first player connected. */

        /**
         * @brief Handles a client request related to the game.
         * 
         * This function processes specific client requests by interacting with the game logic.
         * 
         * @param request The request string from the client.
         * @param args The packet containing additional arguments for the request.
         * @param data The packet to store the response data.
         * @param index The index of the client in the `clients` vector.
         * @return A status code indicating the result of the request handling.
         */
        StatusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) override;

        /**
         * @brief Retrieves game data such as grids, combos, and scores.
         * 
         * @param grids A vector to store the game grids.
         * @param combos A vector to store the combo counts.
         * @param scores A vector to store the player scores.
         */
        void getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores);

        /**
         * @brief Handles a client disconnection.
         * 
         * This function is called when a client disconnects from the server.
         * 
         * @param index The index of the disconnected client in the `clients` vector.
         */
        void disconnected(size_t index) override;

        /**
         * @brief Sets the index of the first player connected.
         * 
         * @param newIndexFirstPlayerConnected The new index of the first player connected.
         */
        void setIndexFirstPlayerConnected(size_t newIndexFirstPlayerConnected) { indexFirstPlayerConnected = newIndexFirstPlayerConnected; }

        /**
         * @brief Gets the index of the first player connected.
         * 
         * @return The index of the first player connected.
         */
        size_t getIndexFirstPlayerConnected() { return indexFirstPlayerConnected; }

        /**
         * @brief Launches the game session.
         * 
         * @param data The packet to store the response data.
         * @param index The index of the client initiating the launch.
         * @return A status code indicating the result of the launch operation.
         */
        StatusInternetCode launch(sf::Packet& data, size_t index);

        /**
         * @brief Sets the type of the game.
         * 
         * @param newTypeGame The new game type as a string.
         */
        void setTypeGame(std::string newTypeGame) { typeGame = newTypeGame; }

        /**
         * @brief Gets the type of the game.
         * 
         * @return The game type as a string.
         */
        std::string getTypeGame() { return typeGame; }

        /**
         * @brief Gets the ID of the winning player.
         * 
         * @return The ID of the winning player.
         */
        int getWinningPlayerId();

    public:
        /**
         * @brief Constructs a ServerGame object.
         * 
         * @param port The port number the server will listen on.
         * @param nbPlayer The maximum number of players allowed.
         * @param typeGame The type of the game as a string.
         */
        ServerGame(int port, size_t nbPlayer, std::string typeGame);

        /**
         * @brief Destructor for the ServerGame class.
         */
        ~ServerGame() override;
};

// Explicit template instantiations for specific game types.
template class ServerGame<RoyalCompetitionGame>;
template class ServerGame<ClassicGame>;
template class ServerGame<DuelGame>;
template class ServerGame<EndlessGame>;
=======
#pragma once

#include "server.hpp"
#include "endlessGame.hpp"
#include "duelGame.hpp"
#include "classicGame.hpp"
#include "royaleCompetitionGame.hpp"
#include "game.hpp"
#include <memory>
#include <algorithm>
#include <typeinfo>
#include <string>

template<typename TypeGame>
class ServerGame: public Server{
	std::string typeGame;
	std::vector<std::string> playerName;
	std::vector<size_t> idOfPlayerTCP;
	std::vector<std::string> observerName;

	std::vector<TypeGame> games;
	size_t maxNbPlayer;
	bool gameLaunched = false;
	size_t indexFirstPlayerConnected = -1;

	StatusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) override;
	void getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores);
	void disconnected(size_t index) override;
	void setIndexFirstPlayerConnected(size_t newIndexFirstPlayerConnected){ indexFirstPlayerConnected = newIndexFirstPlayerConnected;}
	size_t getIndexFirstPlayerConnected(){return indexFirstPlayerConnected;}
	StatusInternetCode launch(sf::Packet& data, size_t index);
	void setTypeGame(std::string newTypeGame){typeGame = newTypeGame;} 
	std::string getTypeGame(){return typeGame;}
	int getWinningPlayerId();

	public:
	ServerGame(int port, size_t nbPlayer, std::string typeGame);
	~ServerGame() override;
};

template class ServerGame<RoyalCompetitionGame>;
template class ServerGame<ClassicGame>;
template class ServerGame<DuelGame>;
template class ServerGame<EndlessGame>;
>>>>>>> main
