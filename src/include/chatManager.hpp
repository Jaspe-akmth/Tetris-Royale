#pragma once
#include <SFML/Network.hpp>
#include <vector>
#include <string>
#include <atomic>
#include <utility>
#include <thread>

class ChatManager {
public:
    static void fetchMessages(sf::TcpSocket& serverDB, std::atomic<bool>& running,
                              std::vector<std::pair<std::string, std::string>>& chatHistory);
    static void sendMessage(sf::TcpSocket& serverDB, std::string message, std::string username);
};