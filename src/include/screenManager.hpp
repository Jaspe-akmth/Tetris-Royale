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
            GameMenuScreen,
            GameModeScreen,
            AddFriendsScreen,
            DeleteFriendsScreen,
            ListFriendsScreen,
            FriendsScreen,
            ManageChatScreen,
            SendChatMenuScreen
        };

        Screen& getCurrentScreen();
        void setCurrentScreen(TypeScreen newScreen);
    private:
        TypeScreen currentScreen;
        std::map<TypeScreen, std::shared_ptr<Screen>> dictionaryScreen;
};
