#include "../include/screenManager.hpp"

// Constructor: initializes the screen manager and sets up all available screens
ScreenManager::ScreenManager(sf::RenderWindow& window,
                             sf::TcpSocket& serverDB,
                             sf::TcpSocket& serverGameController,
                             sf::TcpSocket& gameServer,
                             std::string& currentUsername)
        : window(window),
          currentUsername(currentUsername),
          currentScreen(TypeScreen::AccountScreen) // Default screen on startup
{
    // Register all screen types and instantiate them with required dependencies
    dictionaryScreen[TypeScreen::MainScreen] = std::make_shared<MainScreen>(this, serverGameController, serverDB);
    dictionaryScreen[TypeScreen::AccountScreen] = std::make_shared<AccountScreen>(this, serverDB, serverGameController, currentUsername);
    dictionaryScreen[TypeScreen::GameMenuScreen] = std::make_shared<GameMenuScreen>(this);
    dictionaryScreen[TypeScreen::GameModeScreen] = std::make_shared<GameModeScreen>(this, serverGameController, gameServer, currentUsername);
    dictionaryScreen[TypeScreen::FriendsScreen] = std::make_shared<FriendsScreen>(this);
    dictionaryScreen[TypeScreen::AddFriendsScreen] = std::make_shared<AddFriendsScreen>(this, serverDB, currentUsername);
    dictionaryScreen[TypeScreen::ListFriendsScreen] = std::make_shared<ListFriendsScreen>(this, currentUsername, serverDB, window);
    dictionaryScreen[TypeScreen::DeleteFriendsScreen] = std::make_shared<DeleteFriendsScreen>(this, serverDB, currentUsername);
    dictionaryScreen[TypeScreen::LeaderboardScreen] = std::make_shared<LeaderboardScreen>(this, window, serverDB);
    dictionaryScreen[TypeScreen::MatchmakingScreen] = std::make_shared<MatchmakingScreen>(this, gameServer, window);
    dictionaryScreen[TypeScreen::JoinGameScreen] = std::make_shared<JoinGameScreen>(this, serverGameController, gameServer, currentUsername);
}

// Destructor (no dynamic cleanup needed since shared_ptr handles memory)
ScreenManager::~ScreenManager(){}

// Returns a reference to the currently active screen
Screen& ScreenManager::getCurrentScreen() {
    return *dictionaryScreen[currentScreen];
}

// Changes the current screen to the specified one
void ScreenManager::setCurrentScreen(TypeScreen newScreen) {
    currentScreen = newScreen;
}

// Returns a reference to the main SFML render window
sf::RenderWindow& ScreenManager::getWindow() {
    return window;
}
