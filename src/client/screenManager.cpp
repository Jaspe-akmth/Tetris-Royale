#include "../include/screenManager.hpp"


ScreenManager::ScreenManager(sf::RenderWindow& window, sf::TcpSocket& dbSocket, sf::TcpSocket& gameSocket, sf::TcpSocket& gameServer, std::string& username)
        : window(window), dbSocket(dbSocket), gameSocket(gameSocket), gameServer(gameServer), currentUsername(username), currentScreen(TypeScreen::AccountScreen)
{
    dictionaryScreen[TypeScreen::MainScreen] = std::make_shared<MainScreen>(this);
    dictionaryScreen[TypeScreen::AccountScreen] = std::make_shared<AccountScreen>(this);
    dictionaryScreen[TypeScreen::GameMenuScreen] = std::make_shared<GameMenuScreen>(this);
    dictionaryScreen[TypeScreen::GameModeScreen] = std::make_shared<GameModeScreen>(this); //TODO
    dictionaryScreen[TypeScreen::FriendsScreen] = std::make_shared<FriendsScreen>(this);
    dictionaryScreen[TypeScreen::AddFriendsScreen] = std::make_shared<AddFriendsScreen>(this);
    dictionaryScreen[TypeScreen::ListFriendsScreen] = std::make_shared<ListFriendsScreen>(this, currentUsername, dbSocket, window);
    dictionaryScreen[TypeScreen::DeleteFriendsScreen] = std::make_shared<DeleteFriendsScreen>(this);
    //dictionaryScreen[TypeScreen::ManageChatScreen] = std::make_shared<ManageChatScreen>(this); //TODO
    dictionaryScreen[TypeScreen::SendChatMenuScreen] = std::make_shared<SendChatMenuScreen>(this);
    dictionaryScreen[TypeScreen::LeaderboardScreen] = std::make_shared<LeaderboardScreen>(this, window);

}

ScreenManager::~ScreenManager(){}

Screen& ScreenManager::getCurrentScreen(){
    return *dictionaryScreen[currentScreen];
}

void ScreenManager::setCurrentScreen(TypeScreen newScreen){
    currentScreen = newScreen;
}

