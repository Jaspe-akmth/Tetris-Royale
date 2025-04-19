#include "../include/screenManager.hpp"

ScreenManager::ScreenManager(): currentScreen(TypeScreen::MainScreen){
    dictionaryScreen[TypeScreen::MainScreen] = std::make_shared<MainScreen>(this);
    dictionaryScreen[TypeScreen::AccountScreen] = std::make_shared<AccountScreen>(this);
    dictionaryScreen[TypeScreen::GameScreen] = std::make_shared<GameScreen>(this);
    dictionaryScreen[TypeScreen::FriendsScreen] = std::make_shared<FriendsScreen>(this);
    dictionaryScreen[TypeScreen::AddFriendsScreen] = std::make_shared<AddFriendsScreen>(this);     
    dictionaryScreen[TypeScreen::DeleteFriendsScreen] = std::make_shared<DeleteFriendsScreen>(this);  

}

ScreenManager::~ScreenManager(){}

Screen& ScreenManager::getCurrentScreen(){
    return *dictionaryScreen[currentScreen];
}

void ScreenManager::setCurrentScreen(TypeScreen newScreen){
    currentScreen = newScreen;
}
