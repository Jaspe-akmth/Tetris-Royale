#include "../include/screenManager.hpp"

ScreenManager::ScreenManager(): currentScreen(TypeScreen::FriendsScreen){
    dictionaryScreen[TypeScreen::MainScreen] = std::make_shared<MainScreen>(this);
    dictionaryScreen[TypeScreen::AccountScreen] = std::make_shared<AccountScreen>(this);    
    dictionaryScreen[TypeScreen::FriendsScreen] = std::make_shared<FriendsScreen>(this);
    // dictionaryScreen[TypeScreen::AddFriendsScreen] = std::make_shared<AddFriendsScreen>(this);
    // dictionaryScreen[TypeScreen::DeleteFriendsScreen] = std::make_shared<DeleteFriendsScreen>(this);
    // dictionaryScreen[TypeScreen::LeaderboardScreen] = std::make_shared<LeaderboardScreen>(this);
    // dictionaryScreen[TypeScreen::SendChatMenuScreen] = std::make_shared<SendChatMenuScreen>(this);   
    // dictionaryScreen[TypeScreen::GameScreen] = std::make_shared<GameScreen>(this);

}

ScreenManager::~ScreenManager(){}

Screen& ScreenManager::getCurrentScreen(){
    return *dictionaryScreen[currentScreen];
}

void ScreenManager::setCurrentScreen(TypeScreen newScreen){
    currentScreen = newScreen;
}
