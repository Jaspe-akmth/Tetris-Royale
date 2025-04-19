#pragma once
#include <memory>
#include <map>

#include "screenInclude.hpp"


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
