#pragma once
#include <memory>
#include <map>

#include "screenInclude.hpp"
#include "accountScreen.hpp"
#include <SFML/Network.hpp>



class ScreenManager{
    public:
        ScreenManager(sf::RenderWindow& window, sf::TcpSocket& dbSocket, sf::TcpSocket& gameSocket, std::string& username);
        ~ScreenManager();
        sf::RenderWindow& getWindow() { return window; }  // Ajoute ça aussi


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
        sf::TcpSocket& gameSocket;
        std::string currentUsername;
        TypeScreen currentScreen;
        std::map<TypeScreen, std::shared_ptr<Screen>> dictionaryScreen;
};
