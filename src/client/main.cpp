#include <string.h>
#include "ncurses.h"
#include <locale.h>
#include "ncursesw/cursesw.h"
#include <memory>  // For std::unique_ptr


#include "endlessGame.hpp"
#include "menuManager.hpp"
#include "displayer.hpp"
#include "bdd.hpp"

void closeProgram(){
    endwin();
    exit(0);
}

template<typename T>
void startingGame(bool colorless){

    T game;
    Displayer displayer(colorless);    
    WINDOW* window = newwin(30, 23, 3, 5);
    
    keypad(window, true);
    nodelay(window, TRUE);

    box(derwin(window, 22, 23, 0, 0), 0, 0);
    displayer.displayGrid(window, game.getGrid());
    wrefresh(window);

    int input = ERR;
    while((input != 'e') && (game.getState() != "Game Over")){
        switch(input){
            default:
                game.userAction(input);
                break;
        }

        game.refreshGrid();
    
        displayer.displayGrid(window, game.getGrid());
        displayer.displayHUD(window, game.getPlayers());
        // displayer.displayScore(window, game.getPlayers());
        // displayer.displayCombo(window, game.getPlayers());
        wrefresh(window);   
        input = wgetch(window); //if Nothing == ERR
    }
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


    Logger::reset();
    initNcurses();
    bool colorless;
    for (int i = 1; i < argc; ++i) { // Start at 1 since argv[0] is the program name
        std::string arg = argv[i];
        if (arg == "--colorless") {
            colorless = true;
        }
    }
    
    MenuManager menuManager(stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> gameMenuItem = { {"Endless Game", [&]{wclear(stdscr); wrefresh(stdscr); nodelay(stdscr, TRUE);startingGame<EndlessGame>(colorless);wclear(stdscr); wrefresh(stdscr);}}, 
                                                                                {"Duel Game (TBA)", []{Logger::add("Starting Duel\n");}}, 
                                                                                {"Royal Game (TBA)", []{Logger::add("Starting Royal\n");}},
                                                                                {"Exit", []{closeProgram();}}
                                                                              };
    std::vector<std::pair<std::string, std::function<void()>>> friendMenuItem = {{"Add friend (TBA)", []{Logger::add("Starting Adding Friend\n");}},
                                                                                 {"Delete friend (TBA)", []{Logger::add("Starting DDelteing Friend\n");}},
                                                                                 {"Exit", []{closeProgram();}}
                                                                                };
    std::vector<std::pair<std::string, std::function<void()>>> accountMenuItem = {{"Create account", []{Logger::add("To do \n");}},
                                                                                 {"Login account", []{Logger::add("To do\n");}},
                                                                                 {"Exit", []{closeProgram();}}
    };


    std::unique_ptr<Menu> gameMenu = std::make_unique<Menu>("Games", gameMenuItem, stdscr);
    std::unique_ptr<Menu> friendMenu = std::make_unique<Menu>("Friend", friendMenuItem, stdscr);
    std::unique_ptr<Menu> accountMenu = std::make_unique<Menu>("Account", accountMenuItem, stdscr);




    menuManager.addMenu(gameMenu.get());
    menuManager.addMenu(friendMenu.get());
    menuManager.addMenu(accountMenu.get());


    menuManager.initializeMenus();

    /////////////////
    DatabaseManager db("database.db");

    db.createUser("player1", "pass123");
    db.createUser("player2", "password456");
    //test connexion
    if (db.loginUser("player1", "pass123")) {
        std::cout << "Connexion réussie !" << std::endl;
    } else {
        std::cout << "Échec de connexion !" << std::endl;
    }

    db.addFriend("player1", "player2");
    // création d'une partie : player1 est l'hôte

    int gameId = db.createGame("player1");
    std::cout << "Partie créée avec ID: " << gameId << std::endl;

    // Envoi d'un message dans le chat par play1

    db.sendMessage("player1", "Salut tout le monde !");
    // Mise à jour du classement : par exemple, ply1 obtient 1000 points

    db.updateLeaderboard("player1", 1000);

    /////////////////
    
    
    int ch = ERR;
    while (true) {
        
        menuManager.displayMenuNames();
        menuManager.handleNavigation(ch);

        wrefresh(stdscr);
        if((ch = wgetch(stdscr)) == ERR) nodelay(stdscr,FALSE);
    }    
}