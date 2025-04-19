#pragma once
#include <memory>
#include <map>
//#include "screenInclude.hpp"
#include "screen.hpp"
#include "friendsScreen.hpp"
#include "accountScreen.hpp"
#include "mainScreen.hpp"

//redefinition to avoid the circular dependance 
class FriendScreen;
class AccountScreen;
class MainScreen;

class ScreenManager{
    public:
        ScreenManager();
        ~ScreenManager();

        enum class TypeScreen{
            MainScreen,
            AccountScreen,
            FriendsScreen,
            SendChatMenuScreen,
            GameScreen,
            LeaderboardScreen,
            AddFriendsScreen,
            DeleteFriendsScreen,
            ListFriendsScreen
        };

        Screen& getCurrentScreen();
        void setCurrentScreen(TypeScreen newScreen);
    private:
        TypeScreen currentScreen;
        std::map<TypeScreen, std::shared_ptr<Screen>> dictionaryScreen;
};
