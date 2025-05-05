#include "../include/screenManager.hpp"


ScreenManager::ScreenManager(sf::RenderWindow& window, sf::TcpSocket& serverDB, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, std::string& currentUsername)
        : window(window), currentUsername(currentUsername), currentScreen(TypeScreen::AccountScreen)
{
    dictionaryScreen[TypeScreen::MainScreen] = std::make_shared<MainScreen>(this);
    dictionaryScreen[TypeScreen::AccountScreen] = std::make_shared<AccountScreen>(this, serverDB, serverGameController, currentUsername);
    dictionaryScreen[TypeScreen::GameMenuScreen] = std::make_shared<GameMenuScreen>(this);
    dictionaryScreen[TypeScreen::GameModeScreen] = std::make_shared<GameModeScreen>(this, serverDB, serverGameController, gameServer, currentUsername); //TODO
    dictionaryScreen[TypeScreen::FriendsScreen] = std::make_shared<FriendsScreen>(this);
    dictionaryScreen[TypeScreen::AddFriendsScreen] = std::make_shared<AddFriendsScreen>(this, serverDB, currentUsername);
    dictionaryScreen[TypeScreen::ListFriendsScreen] = std::make_shared<ListFriendsScreen>(this, currentUsername, serverDB, window);
    dictionaryScreen[TypeScreen::DeleteFriendsScreen] = std::make_shared<DeleteFriendsScreen>(this, serverDB, currentUsername);
    dictionaryScreen[TypeScreen::LeaderboardScreen] = std::make_shared<LeaderboardScreen>(this, window, serverDB);
    dictionaryScreen[TypeScreen::MatchmakingScreen] = std::make_shared<MatchmakingScreen>(this, gameServer, window);
    dictionaryScreen[TypeScreen::JoinGameScreen] = std::make_shared<JoinGameScreen>(this, serverGameController, gameServer, currentUsername);
    //dictionaryScreen[TypeScreen::GameGuiScreen] = std::make_shared<GameGuiScreen>(window, sf::RenderStates::Default);

}


ScreenManager::~ScreenManager(){}
 
Screen& ScreenManager::getCurrentScreen(){
    return *dictionaryScreen[currentScreen];
}

void ScreenManager::setCurrentScreen(TypeScreen newScreen){
    currentScreen = newScreen;
}

sf::RenderWindow& ScreenManager::getWindow() {
    return window;
}
