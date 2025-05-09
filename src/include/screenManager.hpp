<<<<<<< HEAD
#pragma once
#include <memory>
#include <map>
#include "screenInclude.hpp"
#include <SFML/Network.hpp>

/**
 * @class ScreenManager
 * @brief Manages the application's screens and handles screen transitions.
 * 
 * This class provides functionality for managing different screens, switching between them,
 * and maintaining references to shared resources such as the render window and sockets.
 */
class ScreenManager {
public:
    /**
     * @brief Constructs a ScreenManager object.
     * 
     * @param window Reference to the SFML render window.
     * @param dbSocket Reference to the database server socket.
     * @param serverGameController Reference to the game controller server socket.
     * @param gameServer Reference to the game server socket.
     * @param currentUsername Reference to the current user's username.
     */
    ScreenManager(sf::RenderWindow& window, sf::TcpSocket& dbSocket, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, std::string& currentUsername);

    /**
     * @brief Destructor for the ScreenManager class.
     */
    ~ScreenManager();

    /**
     * @brief Gets the SFML render window.
     * 
     * @return A reference to the render window.
     */
    sf::RenderWindow& getWindow();

    /**
     * @enum TypeScreen
     * @brief Enumerates the different types of screens in the application.
     */
    enum class TypeScreen {
        MainScreen,
        AccountScreen,
        GameMenuScreen,
        GameModeScreen,
        AddFriendsScreen,
        DeleteFriendsScreen,
        ListFriendsScreen,
        FriendsScreen,
        ManageChatScreen,
        LeaderboardScreen,
        MatchmakingScreen,
        JoinGameScreen
    };

    /**
     * @brief Gets the current active screen.
     * 
     * @return A reference to the current screen.
     */
    Screen& getCurrentScreen();

    /**
     * @brief Sets the current active screen.
     * 
     * @param newScreen The type of the new screen to set as active.
     */
    void setCurrentScreen(TypeScreen newScreen);

private:
    sf::RenderWindow& window; /**< Reference to the SFML render window. */
    std::string& currentUsername; /**< Reference to the current user's username. */
    TypeScreen currentScreen; /**< The currently active screen. */
    std::map<TypeScreen, std::shared_ptr<Screen>> dictionaryScreen; /**< A map of screen types to their corresponding screen objects. */
};
=======
#pragma once
#include <memory>
#include <map>
#include "screenInclude.hpp"
#include <SFML/Network.hpp>

class ScreenManager{
public:
    ScreenManager(sf::RenderWindow& window, sf::TcpSocket& dbSocket, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, std::string& currentUsername);
    ~ScreenManager();

    sf::RenderWindow& getWindow();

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
        LeaderboardScreen,
        MatchmakingScreen,
        JoinGameScreen
    };
    Screen& getCurrentScreen();
    void setCurrentScreen(TypeScreen newScreen);

private:
    sf::RenderWindow& window;
    std::string& currentUsername;
    TypeScreen currentScreen;
    std::map<TypeScreen, std::shared_ptr<Screen>> dictionaryScreen;
};
>>>>>>> main
