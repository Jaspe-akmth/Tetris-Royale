#pragma once
#include <memory>
#include <map>
#include "screenInclude.hpp"
//#include "endlessGame.hpp"
//#include "serverConst.hpp"
#include <SFML/Network.hpp>

class ScreenManager{
public:
    ScreenManager(sf::RenderWindow& window, sf::TcpSocket& dbSocket, sf::TcpSocket& gameSocket, sf::TcpSocket& gameServer, std::string& currentUsername);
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
        LeaderboardScreen
    };
    Screen& getCurrentScreen();
    void setCurrentScreen(TypeScreen newScreen);

private:
    std::map<TypeScreen, std::shared_ptr<Screen>> dictionaryScreen;
    sf::RenderWindow& window;
    std::string& currentUsername;
    TypeScreen currentScreen;
};
