// #include <string.h>
// #include "ncurses.h"
#include <locale.h>
#include "ncursesw/cursesw.h"
#include<SFML/Network.hpp>

#include "endlessGame.hpp"
#include "menuManager.hpp"
#include "displayer.hpp"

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
    wtimeout(window, 85); //milliseconds 


    box(derwin(window, 22, 23, 0, 0), 0, 0);
    displayer.displayGrid(window, game.getGrid());
    wrefresh(window);

    int input = ERR;
    sf::Clock timer;
    while(((input=wgetch(window)) != 'e') &&
		    (game.getState() != "Game Over")){
        switch(input){
            default:
                game.userAction(input);
                break;
        }
        if (timer.getElapsedTime().asMilliseconds > 30){
            Packet receivedPacket;
            std::string messageGrid; 
            int linesBreak;
            //if (socket.receive(receivedPacket) == sf::Socket::Done){
            // receivedPacket >> messageGrid >> linesBreak;
            // fonction qui permet de traiter les nouvelles informations que tu as reçu du serveur
            game.updateGridAndBroadcast(messageGrid, linesBreak);
            // }
            timer.restart();
        } 
        game.refreshGrid();
    
        displayer.displayGrid(window, game.getGrid());
        displayer.displayHUD(window, game.getPlayers());
        //fonction qui recoit des infos du serveur pour mettre à jour la grille
	wrefresh(window);   
	Logger::add("On boucle");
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
    Menu* gameMenu = new Menu("Games", gameMenuItem, stdscr);
    Menu* friendMenu = new Menu("Friend", friendMenuItem, stdscr);
    
    menuManager.addMenu(gameMenu);
    menuManager.addMenu(friendMenu);
    
    menuManager.initializeMenus();    
    
    
    int ch = ERR;
    while (true) {
        
        menuManager.displayMenuNames();
        menuManager.handleNavigation(ch);

        wrefresh(stdscr);
        if((ch = wgetch(stdscr)) == ERR) nodelay(stdscr,FALSE);
    }    
}
