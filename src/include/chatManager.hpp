#pragma once

#include <string>
#include <vector>
#include <ncurses.h>
#include <SFML/Network.hpp>
#include "bdd.hpp"

class ChatManager {
public:
    ChatManager(DatabaseManager& db, sf::TcpSocket& clientSocket, const std::string& username);
    void startChat();

private:
    DatabaseManager& db;
    sf::TcpSocket& clientSocket;
    std::string username;
    WINDOW* chatWin;
    WINDOW* inputWin;

    void displayMessages(const std::vector<std::pair<std::string, std::string>>& messages);
    std::string getUserInput();
};

