#pragma once
#include <memory>
#include <map>
#include "SFML/Network.hpp"

#include "screenInclude.hpp"
#include "../include/endlessGame.hpp"
#include "../include/serverConst.hpp"
#include <SFML/Network.hpp>



class ScreenManager{
    public:
//<<<<<<< src/include/screenManager.hpp
        ScreenManager(sf::RenderWindow& window, sf::TcpSocket& serverDB, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, std::string& username);
//=======
//        ScreenManager(sf::RenderWindow& window, sf::TcpSocket& dbSocket, sf::TcpSocket& gameSocket, std::string& username);
//>>>>>>> src/include/screenManager.hpp
        ~ScreenManager();
        sf::RenderWindow& getWindow() { return window; }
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
        std::string currentUsername;
        TypeScreen currentScreen;
        std::map<TypeScreen, std::shared_ptr<Screen>> dictionaryScreen;
};
