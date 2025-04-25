#include "../include/screenManager.hpp"

//<<<<<<< src/client/screenManager.cpp
ScreenManager::ScreenManager(sf::RenderWindow& window, sf::TcpSocket& serverDB, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, std::string& username): currentScreen(TypeScreen::AccountScreen), currentUsername(username){
//=======
//ScreenManager::ScreenManager(sf::RenderWindow& window, sf::TcpSocket& dbSocket, sf::TcpSocket& gameSocket, std::string& username)
//        : window(window), dbSocket(dbSocket), gameSocket(gameSocket), currentUsername(username), currentScreen(TypeScreen::AccountScreen)
//{

//>>>>>>> src/client/screenManager.cpp
    dictionaryScreen[TypeScreen::MainScreen] = std::make_shared<MainScreen>(this);
    dictionaryScreen[TypeScreen::AccountScreen] = std::make_shared<AccountScreen>(this, serverDB, serverGameController);
    dictionaryScreen[TypeScreen::GameMenuScreen] = std::make_shared<GameMenuScreen>(this);
    dictionaryScreen[TypeScreen::GameModeScreen] = std::make_shared<GameModeScreen>(this, serverGameController, gameServer);
    dictionaryScreen[TypeScreen::FriendsScreen] = std::make_shared<FriendsScreen>(this);
//<<<<<<< src/client/screenManager.cpp
    dictionaryScreen[TypeScreen::AddFriendsScreen] = std::make_shared<AddFriendsScreen>(this, serverDB, username);
    dictionaryScreen[TypeScreen::ListFriendsScreen] = std::make_shared<ListFriendsScreen>(this, currentUsername, serverDB);   
    dictionaryScreen[TypeScreen::DeleteFriendsScreen] = std::make_shared<DeleteFriendsScreen>(this, serverDB, username);  
    dictionaryScreen[TypeScreen::SendChatMenuScreen] = std::make_shared<SendChatMenuScreen>(this);
    dictionaryScreen[TypeScreen::LeaderboardScreen] = std::make_shared<LeaderboardScreen>(this, window, serverDB);

//=======
//    dictionaryScreen[TypeScreen::AddFriendsScreen] = std::make_shared<AddFriendsScreen>(this);
//    dictionaryScreen[TypeScreen::ListFriendsScreen] = std::make_shared<ListFriendsScreen>(this, currentUsername, dbSocket);
//    dictionaryScreen[TypeScreen::DeleteFriendsScreen] = std::make_shared<DeleteFriendsScreen>(this);
//    dictionaryScreen[TypeScreen::ManageChatScreen] = std::make_shared<ManageChatScreen>(this);
//    dictionaryScreen[TypeScreen::SendChatMenuScreen] = std::make_shared<SendChatMenuScreen>(this);
//    dictionaryScreen[TypeScreen::LeaderboardScreen] = std::make_shared<LeaderboardScreen>(this, window);
//>>>>>>> src/client/screenManager.cpp
}


ScreenManager::~ScreenManager(){}

Screen& ScreenManager::getCurrentScreen(){
    return *dictionaryScreen[currentScreen];
}

void ScreenManager::setCurrentScreen(TypeScreen newScreen){
    currentScreen = newScreen;
}
