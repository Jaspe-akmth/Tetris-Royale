#pragma once
#include "serverConst.hpp"
#include <SFML/Network.hpp>
#include "logger.hpp"
#include <chrono>
#include <iostream>
#include <string>
#include <variant>

/**
 * @class Server
 * @brief Represents a server that handles client connections and requests.
 * 
 * This class provides functionality for managing a TCP server, handling client requests,
 * and logging server activity. It is designed to be extended for specific server implementations.
 */
class Server {
    private:
        sf::TcpListener listener; /**< The TCP listener for accepting client connections. */
        std::vector<sf::TcpSocket*> clients; /**< A vector of pointers to connected client sockets. */
        sf::SocketSelector selector; /**< A socket selector for managing multiple client connections. */
        int port; /**< The port number the server is listening on. */

        /**
         * @brief Initializes the TCP listener.
         * 
         * This function sets up the listener to accept incoming connections.
         * 
         * @return True if the listener was successfully initialized, false otherwise.
         */
        virtual bool initListener() final;

        /**
         * @brief Handles a client request.
         * 
         * This pure virtual function must be implemented by derived classes to process
         * specific client requests.
         * 
         * @param request The request string from the client.
         * @param args The packet containing additional arguments for the request.
         * @param data The packet to store the response data.
         * @param index The index of the client in the `clients` vector.
         * @return A status code indicating the result of the request handling.
         */
        virtual StatusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) = 0;

    public:
        /**
         * @brief Constructs a Server object.
         * 
         * @param port The port number the server will listen on.
         */
        Server(int port);

        /**
         * @brief Destructor for the Server class.
         */
        virtual ~Server();

        /**
         * @brief The main loop of the server.
         * 
         * This function handles incoming connections, processes client requests,
         * and manages the server's lifecycle.
         * 
         * @return An integer status code indicating the result of the server's execution.
         */
        virtual int main() final;

        /**
         * @brief Handles a client disconnection.
         * 
         * This function is called when a client disconnects from the server.
         * 
         * @param index The index of the disconnected client in the `clients` vector.
         */
        virtual void disconnected(size_t index);

        /**
         * @brief Logs data to the server's log file.
         * 
         * This function appends the provided data to the server's log file.
         * 
         * @tparam T The type of data to log.
         * @param data The data to log.
         * @param end The character to append at the end of the log entry (default is a newline).
         */
        template <typename T>
        void addLogs(const T& data, const char end = '\n') {
            Logger::add("Server" + std::to_string(port), data, end);
        }

        /**
         * @brief Gets the server's port number.
         * 
         * @return The port number the server is listening on.
         */
        virtual int getServerPort() final { return port; }

        /**
         * @brief Sets the server's port number.
         * 
         * @param newPort The new port number to set.
         */
        virtual void setServerPort(int newPort) final { port = newPort; }
};