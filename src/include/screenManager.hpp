#pragma once
#include <memory>
#include <map>
#include "screenInclude.hpp"
//#include "endlessGame.hpp"
//#include "serverConst.hpp"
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
        JoinGameScreen,
        PlayerOrObserverScreen
    };
    Screen& getCurrentScreen();
    void setCurrentScreen(TypeScreen newScreen);

    private:
    std::string currentUsername;
    TypeScreen currentScreen;
    std::map<TypeScreen, std::shared_ptr<Screen>> dictionaryScreen;
    sf::RenderWindow& window;
};
