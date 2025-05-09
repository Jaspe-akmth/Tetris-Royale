#pragma once
#include <SFML/Network.hpp>
#include <vector>
#include <string>
#include <atomic>
#include <utility>
#include <thread>
#include <iostream>
#include "globalState.hpp"

/**
 * @class ChatManager
 * @brief Manages chat-related functionalities, including fetching and sending messages.
 */
class ChatManager {
public:
    /**
     * @brief Fetches messages from the server and updates the chat history.
     * 
     * This function runs in a loop while the `running` flag is true, continuously
     * fetching messages from the server and appending them to the chat history.
     * 
     * @param serverDB Reference to the TCP socket used for communication with the server.
     * @param running Atomic boolean flag to control the fetching loop.
     * @param chatHistory Reference to a vector storing pairs of usernames and messages.
     */
    static void fetchMessages(sf::TcpSocket& serverDB, std::atomic<bool>& running,
                              std::vector<std::pair<std::string, std::string>>& chatHistory);

    /**
     * @brief Sends a message to the server.
     * 
     * This function sends a message along with the username of the sender to the server.
     * 
     * @param serverDB Reference to the TCP socket used for communication with the server.
     * @param message The message to be sent.
     * @param username The username of the sender.
     */
    static void sendMessage(sf::TcpSocket& serverDB, std::string message, std::string username);
};