#include <string.h>
#include "ncurses.h"
#include <locale.h>
#include "ncursesw/cursesw.h"
#include <memory>  // For std::unique_ptr
#include<SFML/Network.hpp>
#include <typeinfo>

#include "window.hpp"
#include "endlessGame.hpp"
#include "menuManager.hpp"
#include "displayer.hpp"
#include "bdd.hpp"
#include "chatManager.hpp"


void closeProgram(){
    endwin();

    exit(0);
}

int main(int argc, const char* argv[]) {
    AccountManager accountManager(db); // Assume AccountManager handles logged-in user info
    User* currentUser = nullptr; // Pointer to store the current user

    MenuManager menuManager(stdscr);

    // Helper function to pick number of players and mode
    auto pickGameOptions = [&]() {
        int numberOfPlayers = 0;
        int selectedMode = 0; // Store mode selection as an integer

        // Window for picking number of players
        WINDOW* playersWin = newwin(10, 40, 5, 5);
        box(playersWin, 0, 0);
        mvwprintw(playersWin, 1, 1, "Pick Number of Players (1-4): ");
        wrefresh(playersWin);

        // Input for number of players
        echo();
        wscanw(playersWin, "%d", &numberOfPlayers);
        noecho();

        // Validate number of players
        if (numberOfPlayers < 1 || numberOfPlayers > 4) {
            mvwprintw(playersWin, 3, 1, "Invalid input. Defaulting to 1 player.");
            numberOfPlayers = 1;
        } else {
            mvwprintw(playersWin, 3, 1, "Selected %d player(s).", numberOfPlayers);
        }
        wrefresh(playersWin);
        wgetch(playersWin);

        // Clear the window to reuse it for picking the game mode
        wclear(playersWin);
        box(playersWin, 0, 0);
        wrefresh(playersWin);

        // Window for picking the game mode
        mvwprintw(playersWin, 1, 1, "Pick Game Mode:");
        mvwprintw(playersWin, 2, 3, "1 - Endless");
        mvwprintw(playersWin, 3, 3, "2 - Duel");
        mvwprintw(playersWin, 4, 3, "3 - Royal");
        mvwprintw(playersWin, 6, 1, "Enter your choice: ");
        wrefresh(playersWin);

        // Input for game mode
        echo();
        wscanw(playersWin, "%d", &selectedMode);
        noecho();

        // Validate game mode selection
        std::string mode;
        switch (selectedMode) {
            case 1:
                mode = "Endless";
                break;
            case 2:
                mode = "Duel";
                break;
            case 3:
                mode = "Royal";
                break;
            default:
                mvwprintw(playersWin, 8, 1, "Invalid mode. Defaulting to Endless.");
                mode = "Endless";
                selectedMode = 1;
                break;
        }

        mvwprintw(playersWin, 8, 1, "Game Created!");
        mvwprintw(playersWin, 9, 1, "Number of Players: %d", numberOfPlayers);
        mvwprintw(playersWin, 10, 1, "Mode: %s", mode.c_str());
        wrefresh(playersWin);
        wgetch(playersWin);

        delwin(playersWin);

        Logger::add("Game created with " + std::to_string(numberOfPlayers) + " players in mode: " + mode);

        // Trigger game logic
        wclear(stdscr);
        wrefresh(stdscr);
        if (mode == "Endless") {
            Logger::add("Starting Endless Game");
            startingGame<EndlessGame>(colorless, db, currentUser->getUsername(), clientSocket); // Pass database and username to the game
        }
    };

    std::vector<std::pair<std::string, std::function<void()>>> gameMenuItem = {
            {"Create Game", [&]() {
                wclear(stdscr);
                wrefresh(stdscr);
                pickGameOptions(); // Call the helper function to handle player/mode selection
                wclear(stdscr);
                wrefresh(stdscr);
            }},
            {"Join Game (TBA)", []() { Logger::add("Joining multiplayer game... (TBA)\n"); }},
            {"Exit", []() { closeProgram(); }}
    };

    auto gameMenu = std::make_unique<Menu>("Games", gameMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> friendMenuItem = {
        {"Add friend", [&currentUser]() {
            if (currentUser) { // Check if currentUser is logged in
                currentUser->addFriend(stdscr);
            } else {
                mvwprintw(stdscr, 5, 2, "No user is currently logged in.");
                wrefresh(stdscr);
                wgetch(stdscr);
            }
        }},
        {"Delete friend", [&currentUser]() {
            if (currentUser) { // Check if currentUser is logged in
                currentUser->removeFriend(stdscr);
            } else {
                mvwprintw(stdscr, 5, 2, "No user is currently logged in.");
                wrefresh(stdscr);
                wgetch(stdscr);
            }
        }},
        {"Friends list", [&currentUser]() {
            if (currentUser) { // Check if currentUser is logged in
                currentUser->seeFriendsList(stdscr);
            } else {
                mvwprintw(stdscr, 5, 2, "No user is currently logged in.");
                wrefresh(stdscr);
                wgetch(stdscr);
            }
        }},
        {"Exit", []() { closeProgram(); }}
    };

    auto friendMenu = std::make_unique<Menu>("Friend", friendMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> chatMenuItem = {
        {"Chat", [&db, &clientSocket, &currentUser]() {
            if (currentUser) {
                ChatManager chatManager(db, clientSocket, currentUser->getUsername());
                chatManager.startChat();
            } else {
                mvwprintw(stdscr, 5, 2, "You need to log in first!");
                wrefresh(stdscr);
                wgetch(stdscr);
            }
        }},
            {"Exit", []() { closeProgram(); }}
    };

    auto chatMenu = std::make_unique<Menu>("Chat", chatMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> leaderboardMenuItem = {
        {"Leaderboard", [&db]() {
            // Récupérer les meilleurs joueurs du mode Endless
            auto topPlayers = db.getLeaderboardForEndless();

            // Créer une nouvelle fenêtre pour afficher le leaderboard
            WINDOW* leaderboardWin = newwin(20, 40, 5, 5);
            box(leaderboardWin, 0, 0);

            mvwprintw(leaderboardWin, 1, 1, "Top Endless Players:");
            for (size_t i = 0; i < topPlayers.size(); ++i) {
                mvwprintw(leaderboardWin, 2 + i, 1, "%zu. %s - %d points", i + 1, topPlayers[i].first.c_str(), topPlayers[i].second);
            }

            wrefresh(leaderboardWin);
            wgetch(leaderboardWin);  // Attendre une touche pour fermer

            delwin(leaderboardWin);  // Fermer la fenêtre
        }},
        {"Exit", []() { closeProgram(); }}
    };

    auto leaderboardMenu = std::make_unique<Menu>("Leaderboard", leaderboardMenuItem, stdscr);

    // Define the Account menu
    std::vector<std::pair<std::string, std::function<void()>>> accountMenuItem = {
            {"Create account", [&accountManager]() {
                accountManager.createAccount(stdscr);
            }},
            {"Login account", [&accountManager, &menuManager, &gameMenu, &friendMenu, &chatMenu, &leaderboardMenu, &currentUser, &clientSocket]() {
                if (accountManager.handleLogin(stdscr) && currentUser != nullptr) {
                    menuManager.addMenu(gameMenu.get());
                    menuManager.addMenu(friendMenu.get());
                    menuManager.addMenu(chatMenu.get());
                    menuManager.addMenu(leaderboardMenu.get());
                    currentUser = accountManager.getCurrentUser();
                    clientSocket.connect("127.0.0.1", 5000);
                }
            }},
            {"Exit", []() { closeProgram(); }}
    };

    auto accountMenu = std::make_unique<Menu>("Account", accountMenuItem, stdscr);

    // Add the Account menu initially
    menuManager.addMenu(accountMenu.get());
    
    // Initialize menus
    menuManager.initializeMenus();
    // Main loop
    int ch = ERR;
    while (true) {
        // Display menu names
        menuManager.displayMenuNames();
        menuManager.handleNavigation(ch);

        wrefresh(stdscr);
        if ((ch = wgetch(stdscr)) == ERR) {
            nodelay(stdscr, FALSE);
        }
    }
}
