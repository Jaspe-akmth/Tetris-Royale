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

template<typename T>
void startingGame(bool colorless, DatabaseManager& db, const std::string& username, sf::TcpSocket& clientSocket) {
    T game(clientSocket);
    Displayer displayer(colorless);
    WINDOW* window = newwin(30, 23, 3, 5);

    keypad(window, true);
    wtimeout(window, 85); //milliseconds


    box(derwin(window, 22, 23, 0, 0), 0, 0);
    displayer.displayGrid(window, game.getGrid());
    wrefresh(window);
    //creates game with status waiting
    db.createGame(username);


    int input = ERR;
    sf::Clock timer;
    while(((input=wgetch(window)) != 'e') &&
		    (game.getState() != "Game Over")){
        switch(input){
            default:
                game.userAction(input);
                break;
        }
        //typeid(game) != typeid(EndlessGame) &&
        if (timer.getElapsedTime().asMilliseconds() > 30){
            game.giveToServer(game.getGrid().getGrid(), 0);
            Logger::add("into getElapsedTime");
            sf::Packet receivedPacket;
            std::string messageGrid; 
            int linesBreak;
            if (clientSocket.receive(receivedPacket) == sf::Socket::Done){
                receivedPacket >> messageGrid >>  linesBreak;
                game.updateGridAndBroadcast(messageGrid, linesBreak);
                Logger::add("Voici le message reçu de la part du client: " + messageGrid);
            }
            timer.restart();
        } 
        game.refreshGrid();
        displayer.displayGrid(window, game.getGrid());
        displayer.displayHUD(window, game.getPlayers());
        wrefresh(window);
    }

    int score = game.getPlayers()[0].getScore();
    db.updateLeaderboard(username, score);

    db.completeGame(username); //change game status to complete

    mvwprintw(window, 12, 1, "Game Over! Score: %d", score);
    wrefresh(window);
    wgetch(window);
    delwin(window);
}

void initNcurses(){
    setlocale(LC_ALL, "");
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, true);
    refresh();
}

int main(int argc, const char* argv[]) {
    sf::TcpSocket clientSocket;
    clientSocket.setBlocking(false);
    DatabaseManager db("database.db");
    AccountManager accountManager(db); // Assume AccountManager handles logged-in user info
    User* currentUser = nullptr; // Pointer to store the current user

    Logger::reset();
    initNcurses();

    bool colorless = false;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--colorless") {
            colorless = true;
        }
    }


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
                if (accountManager.handleLogin(stdscr)) {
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


/////////////////

//db.addFriend("player1", "player2");
// création d'une partie : player1 est l'hôte

//int gameId = db.createGame("player1");
//std::cout << "Partie créée avec ID: " << gameId << std::endl;

// Envoi d'un message dans le chat par play1

//db.sendMessage("player1", "Salut tout le monde !");
// Mise à jour du classement : par exemple, ply1 obtient 1000 points

//db.updateLeaderboard("player1", 1000);

/////////////////