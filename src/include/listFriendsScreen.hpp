<<<<<<< HEAD
#pragma once
#include "screen.hpp"
#include "screenManager.hpp"
#include "button.hpp"
#include "textButton.hpp"

#include <SFML/Network.hpp>
#include <iostream>
#include <thread>

/**
 * @class ListFriendsScreen
 * @brief Represents the screen for displaying a user's friends list.
 * 
 * This class manages the user interface and interactions for viewing and managing the friends list.
 * It inherits from the base `Screen` class.
 */
class ListFriendsScreen : public Screen {
public:
    /**
     * @brief Constructs a ListFriendsScreen object.
     * 
     * @param screenManager Pointer to the screen manager for handling screen transitions.
     * @param currentUsername Reference to the username of the current user.
     * @param serverDB Reference to the database server socket.
     * @param window Reference to the render window.
     */
    ListFriendsScreen(ScreenManager* screenManager, std::string& currentUsername, sf::TcpSocket& serverDB, sf::RenderWindow& window);

    /**
     * @brief Destructor for the ListFriendsScreen class.
     */
    ~ListFriendsScreen();

    /**
     * @brief Handles user input events.
     * 
     * This function processes events such as mouse clicks or keyboard input
     * to interact with the friends list screen.
     * 
     * @param event The SFML event to handle.
     */
    void handleEvent(const sf::Event& event) override;

    /**
     * @brief Draws the friends list screen elements to the target.
     * 
     * This function is responsible for rendering the friends list and its UI components
     * to the specified render target.
     * 
     * @param target The render target to draw to.
     * @param states The render states to apply during drawing.
     */
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    ScreenManager* screenManager; /**< Pointer to the screen manager for handling screen transitions. */
    std::string& currentUsername; /**< Reference to the username of the current user. */
    sf::TcpSocket& serverDB; /**< Reference to the database server socket. */
    sf::RenderWindow& window; /**< Reference to the render window. */
    std::vector<std::string> friendsList; /**< A vector containing the list of friends. */

    /**
     * @brief Fetches the friends list from the server.
     * 
     * @param username The username of the current user.
     * @param serverDB Reference to the database server socket.
     * @return A vector of strings containing the friends' usernames.
     */
    std::vector<std::string> fetchFriendsList(const std::string& username, sf::TcpSocket& serverDB);

    /**
     * @brief Displays the friends list on the screen.
     * 
     * @param target The render target to draw to.
     * @param states The render states to apply during drawing.
     * @param friendsList The list of friends to display.
     */
    void displayFriendsList(sf::RenderTarget& target, sf::RenderStates states, std::vector<std::string> friendsList) const;
};
=======
#pragma once
#include "screen.hpp"
#include "screenManager.hpp"
#include "button.hpp"
#include "textButton.hpp"

#include <SFML/Network.hpp>
#include <iostream>

#include <thread>

class ListFriendsScreen : public Screen {
public:
    ListFriendsScreen(ScreenManager* screenManager, std::string& currentUsername, sf::TcpSocket& serverDB, sf::RenderWindow& window);
    ~ListFriendsScreen();

    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    ScreenManager* screenManager;
    std::string& currentUsername;
    sf::TcpSocket& serverDB;
    sf::RenderWindow& window;
    std::vector<std::string> friendsList;

    std::vector<std::string> fetchFriendsList(const std::string& username, sf::TcpSocket& serverDB);
    void displayFriendsList(sf::RenderTarget& target, sf::RenderStates states, std::vector<std::string> friendsList) const;
};
>>>>>>> main
