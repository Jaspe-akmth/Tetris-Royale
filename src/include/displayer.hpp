#pragma once

#include <unordered_map>
#include "ncursesw/cursesw.h"
#include "grid.hpp"

/**
 * @class Displayer
 * @brief Handles the display of various game elements using ncurses windows.
 * 
 * This class manages the graphical representation of the game, including grids, HUD, matchmaking, and chat windows.
 */
class Displayer {
    private:
        bool colorless; /**< Indicates whether the display is in colorless mode. */
        std::vector<WINDOW*> windowsGame; /**< A vector of ncurses windows for the game. */
        WINDOW* matchmakingWindow; /**< The ncurses window for matchmaking. */
        WINDOW* pageOfRequestPort = newwin(20, 60, 5, 5); /**< The ncurses window for requesting a port. */
        int playerNum; /**< The player number. */
        
    public:
        /**
         * @brief Constructs a Displayer object.
         * 
         * @param colorless Indicates whether the display should be in colorless mode.
         */
        Displayer(bool colorless);

        /**
         * @brief Displays the game grid in the specified window.
         * 
         * @param window The ncurses window to display the grid in.
         * @param grid The grid to display.
         * @param playerNum The player number.
         * @param targetId The target ID.
         */
        void displayGrid(WINDOW* window, Grid& grid, bool playerNum, bool targetId);

        /**
         * @brief Displays the HUD (Heads-Up Display) in the specified window.
         * 
         * @param window The ncurses window to display the HUD in.
         * @param score The player's score.
         * @param combo The player's combo count.
         */
        void displayHUD(WINDOW* window, int score, int combo);

        /**
         * @brief Initializes color pairs for the display.
         */
        void initColors();

        /**
         * @brief Initializes the game windows for the specified number of players.
         * 
         * @param nbPlayer The number of players.
         */
        void initWindowGame(int nbPlayer);

        /**
         * @brief Initializes the matchmaking window.
         */
        void initWindowMatchmaking();

        /**
         * @brief Gets the game windows.
         * 
         * @return A vector of ncurses windows for the game.
         */
        std::vector<WINDOW*> getWindowsGame();

        /**
         * @brief Gets a specific matchmaking window.
         * 
         * @param i The index of the matchmaking window to retrieve.
         * @return The ncurses window for matchmaking.
         */
        WINDOW* getWindowMatchmaking(int i);

        /**
         * @brief Gets the color pair associated with a specific color.
         * 
         * @param color The name of the color.
         * @return The color pair ID.
         */
        int getColorPair(const std::string& color);

        /**
         * @brief Displays the game elements, including grids, scores, and combos.
         * 
         * @param grids A vector of grids to display.
         * @param score A vector of player scores.
         * @param combo A vector of player combo counts.
         * @param targetId The target ID.
         * @param isFlashed Indicates whether the display should be flashed.
         */
        void displayGame(std::vector<Grid>& grids, std::vector<int> score, std::vector<int> combo, int targetId, bool isFlashed);

        /**
         * @brief Displays the matchmaking screen.
         * 
         * @param usernamesPlayers A vector of usernames of players.
         * @param usernamesObservers A vector of usernames of observers.
         * @param gamePort The game port.
         */
        void displayMatchmaking(std::vector<std::string> usernamesPlayers, std::vector<std::string> usernamesObservers, int gamePort);

        /**
         * @brief Displays the page for requesting a port.
         * 
         * @param port The port to request.
         */
        void displayPageOfRequestPort(int& port);

        /**
         * @brief Gets the matchmaking window.
         * 
         * @return The ncurses window for matchmaking.
         */
        WINDOW* getMatchmakingWindow();

        /**
         * @brief Sets the player number.
         * 
         * @param newPlayerNum The new player number to set.
         */
        void setPlayerNum(int newPlayerNum);

        /**
         * @brief Asks whether the user is a player.
         * 
         * @return True if the user is a player, false otherwise.
         */
        bool askIsPlayer();

        /**
         * @brief Initializes the chat window.
         */
        void initWindowChat();

        /**
         * @brief Gets the chat window.
         * 
         * @return The ncurses window for the chat.
         */
        WINDOW* getChatWindow();
		WINDOW* chatWindow = nullptr; /**< The ncurses window for the chat. */

};