<<<<<<< HEAD
#pragma once
#include "menu.hpp"
#include <form.h>
#include <thread>
#include <SFML/Network.hpp>
#include <cstring>
#include <sstream>
#include <typeinfo>
#include <chrono>
#include <mutex>
#include "endlessGame.hpp"
#include "displayer.hpp"
#include "serverConst.hpp"
#include "globalState.hpp"
#include <iostream>
#include <ncurses.h>
#include <string>
#include <vector>

/**
 * @class MenuManager
 * @brief Manages multiple menus and handles user interactions.
 * 
 * This class provides functionality for managing menus, navigating between them,
 * handling chat messages, and displaying various UI elements.
 */
class MenuManager {
private:
    /**
     * @brief A vector containing chat messages received.
     */
    std::vector<std::string> chatMessages;

    /**
     * @brief Mutex for safely accessing chat messages between threads.
     */
    std::mutex chatMutex;

    /**
     * @brief Indicates whether the chat thread is running.
     */
    bool chatThreadRunning = true;

    /**
     * @brief Thread for handling chat-related operations.
     */
    std::thread chatThread;

    /**
     * @brief A vector of pointers to menus managed by the MenuManager.
     */
    std::vector<Menu*> menus;

    /**
     * @brief The index of the currently active menu.
     */
    size_t current_menu_index = 0;

    /**
     * @brief Pointer to the ncurses window for displaying menus.
     */
    WINDOW* menuWindow;

    /**
     * @brief Pointer to a persistent message window for displaying messages.
     */
    WINDOW* persistentMessageWin = nullptr;

public:
    /**
     * @brief Constructs a MenuManager object.
     * 
     * @param win Pointer to the ncurses window for displaying menus.
     */
    MenuManager(WINDOW* win);

    /**
     * @brief Destructor for the MenuManager class.
     */
    ~MenuManager();

    /**
     * @brief Adds a menu to the MenuManager.
     * 
     * @param menu Pointer to the menu to add.
     */
    void addMenu(Menu* menu);

    /**
     * @brief Initializes the menus managed by the MenuManager.
     */
    void initializeMenus();

    /**
     * @brief Displays the names of all menus.
     */
    void displayMenuNames();

    /**
     * @brief Switches to a different menu by index.
     * 
     * @param number The index of the menu to switch to.
     */
    void switchMenu(int number);

    /**
     * @brief Handles navigation within the current menu.
     * 
     * @param ch The input character for navigation.
     */
    void handleNavigation(int ch);

    /**
     * @brief Displays an account form for user input.
     * 
     * @return A pair containing the username and password entered by the user.
     */
    std::pair<std::string, std::string> accountForm();

    /**
     * @brief Manages the friends form for adding or removing friends.
     * 
     * @return The username entered in the friends form.
     */
    std::string manageFriendsForm();

    /**
     * @brief Displays the list of friends.
     * 
     * @param friendsList A vector of strings containing the friends' usernames.
     */
    void displayFriendsList(std::vector<std::string> friendsList);

    /**
     * @brief Manages the chat interface.
     * 
     * @return The message entered by the user.
     */
    std::string manageChat();

    /**
     * @brief Gets the list of menus managed by the MenuManager.
     * 
     * @return A constant reference to the vector of menus.
     */
    const std::vector<Menu*>& getMenus() const;

    /**
     * @brief Gets the number of players in the current game.
     * 
     * @return The number of players.
     */
    int getNumberPlayer();

    /**
     * @brief Gets the type of the current game.
     * 
     * @return A string representing the game type.
     */
    std::string getTypeGame();

    /**
     * @brief Displays a message in the persistent message window.
     * 
     * @param message The message to display.
     */
    void displayMessage(std::string message);

    /**
     * @brief Displays the leaderboard on the screen.
     * 
     * @param leaderboard A vector of pairs containing usernames and their corresponding scores.
     */
    void displayLeaderboard(const std::vector<std::pair<std::string, int>>& leaderboard);
};
=======
#pragma once
#include "menu.hpp"
#include <form.h>
#include <thread>
#include <SFML/Network.hpp>  // Inclure l'en-tête de SFML pour les sockets réseau
#include <cstring>
#include <sstream>
#include <typeinfo>
#include <chrono>
#include <mutex>
#include "endlessGame.hpp"
#include "displayer.hpp"
#include "serverConst.hpp"
#include "globalState.hpp"
#include <iostream>
#include <ncurses.h>
#include <string>

class MenuManager {
private:
    std::vector<std::string> chatMessages;  // Contient les messages reçus
    std::mutex chatMutex;                   // Mutex pour accéder aux messages de manière sûre entre threads
    bool chatThreadRunning = true;
    std::thread chatThread;

    std::vector<Menu*> menus;
    size_t current_menu_index = 0;
    WINDOW* menuWindow;
    WINDOW* persistentMessageWin = nullptr; // Stocke la fenêtre de message


public:
    MenuManager(WINDOW* win);
    ~MenuManager();


    void addMenu(Menu* menu);
    void initializeMenus();
    void displayMenuNames();
    void switchMenu(int number);
    void handleNavigation(int ch);
    std::pair<std::string, std::string> accountForm();
    std::string manageFriendsForm();
    void displayFriendsList(std::vector<std::string>);
    std::string manageChat();
    const std::vector<Menu*>& getMenus() const;
	int getNumberPlayer();
	std::string getTypeGame();
    void displayMessage(std::string);
    void displayLeaderboard(const std::vector<std::pair<std::string, int>>& leaderboard);
};
>>>>>>> main
