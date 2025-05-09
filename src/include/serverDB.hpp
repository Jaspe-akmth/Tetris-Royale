<<<<<<< HEAD
#pragma once

#include <string>
#include <iostream>
#include <vector>

#include "bdd.hpp"
#include "server.hpp"

/**
 * @class ServerDB
 * @brief Represents a database server that handles client requests related to database operations.
 * 
 * This class extends the `Server` class and provides functionality for managing a database
 * and processing client requests specific to database interactions.
 */
class ServerDB : public Server {
    private:
        /**
         * @brief The database manager for interacting with the SQLite database.
         */
        DatabaseManager db = DatabaseManager("database.sqlite3");

        /**
         * @brief Handles a client request related to database operations.
         * 
         * This function processes specific client requests by interacting with the database.
         * 
         * @param request The request string from the client.
         * @param args The packet containing additional arguments for the request.
         * @param data The packet to store the response data.
         * @param index The index of the client in the `clients` vector.
         * @return A status code indicating the result of the request handling.
         */
        StatusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) override;

    public:
        /**
         * @brief Constructs a ServerDB object.
         */
        ServerDB();

        /**
         * @brief Destructor for the ServerDB class.
         */
        ~ServerDB() override;
};
=======
#pragma once

#include <string>
#include <iostream>
#include <vector>

#include "bdd.hpp"
#include "server.hpp"

class ServerDB:public Server{
	DatabaseManager db = DatabaseManager("database.sqlite3");
	StatusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) override;
	
	public:
		ServerDB();
		~ServerDB() override;
};
>>>>>>> main
