
#pragma once
#include <memory>
#include <map>
#include "screenInclude.hpp"
#include "../include/endlessGame.hpp"
#include "../include/serverConst.hpp"
#include <SFML/Network.hpp>
class ScreenManager{
public:
    ScreenManager(sf::RenderWindow& window, sf::TcpSocket& dbSocket, sf::TcpSocket& gameSocket, sf::TcpSocket& gameServer, std::string& username);
    ~ScreenManager();
    sf::RenderWindow& getWindow() { return window; }
    sf::TcpSocket& getGameServerSocket() { return gameServer; }
    sf::TcpSocket& getDBSocket() { return dbSocket; }
    sf::TcpSocket& getGameSocket() { return gameSocket; }
    std::string& getUsername() { return currentUsername; }
    enum class TypeScreen{
        MainScreen,
        AccountScreen,
        GameMenuScreen,
        GameModeScreen,
        AddFriendsScreen,
        DeleteFriendsScreen,
        ListFriendsScreen,
        FriendsScreen,
        ManageChatScreen,
        SendChatMenuScreen,
        LeaderboardScreen
    };
    Screen& getCurrentScreen();
    void setCurrentScreen(TypeScreen newScreen);
private:
    sf::RenderWindow& window;
    sf::TcpSocket& dbSocket;
    sf::TcpSocket& gameServer;
    sf::TcpSocket& gameSocket;
    std::string currentUsername;
    TypeScreen currentScreen;
    std::map<TypeScreen, std::shared_ptr<Screen>> dictionaryScreen;
};