#pragma once
#include <memory>
#include <map>
#include "screenInclude.hpp"
#include <SFML/Network.hpp>

class ScreenManager{
public:
    ScreenManager(sf::RenderWindow& window, sf::TcpSocket& dbSocket, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, std::string& currentUsername);
    ~ScreenManager();

    sf::RenderWindow& getWindow();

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
        LeaderboardScreen,
        MatchmakingScreen,
        JoinGameScreen
    };
    Screen& getCurrentScreen();
    void setCurrentScreen(TypeScreen newScreen);

private:
    sf::RenderWindow& window;
    std::string& currentUsername;
    TypeScreen currentScreen;
    std::map<TypeScreen, std::shared_ptr<Screen>> dictionaryScreen;
};
