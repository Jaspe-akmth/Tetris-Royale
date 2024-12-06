#include "endlessGame.hpp"
#include "ncursesw/cursesw.h"
#include "displayer.hpp"
#include <locale.h>
#include <string.h>



#include "ncurses.h"
#include "menuManager.hpp"
void closeProgram(MenuManager menuManager);
void startingGame();


int main() {
    Logger::reset();

    setlocale(LC_ALL, "");
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, true);
    nodelay(stdscr, FALSE);
    refresh();

    // Menu window
    MenuManager menuManager(stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> gameMenuItem = { {"Endless Game", []{wclear(stdscr);nodelay(stdscr, TRUE);startingGame();wclear(stdscr);}}, 
                                                                                {"Duel Game (TBA)", []{Logger::add("Starting Duel\n");}}, 
                                                                                {"Royal Game (TBA)", []{Logger::add("Starting Royal\n");}},
                                                                                {"Exit", [&menuManager]{closeProgram(menuManager);}}
                                                                              };
    std::vector<std::pair<std::string, std::function<void()>>> friendMenuItem = {{"Add friend (TBA)", []{Logger::add("Starting Adding Friend\n");}},
                                                                                 {"Delete friend (TBA)", []{Logger::add("Starting DDelteing Friend\n");}},
                                                                                 {"Exit", [&menuManager]{closeProgram(menuManager);}}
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

void closeProgram(MenuManager menuManager){
    for (auto& menu : menuManager.getMenus())
        delete menu;
    endwin();
    exit(0);
}

void startingGame(){

    EndlessGame game;
    Displayer displayer;

    displayer.displayGrid(stdscr, game.getGrid());
    wrefresh(stdscr);

    int input;
    auto lastTime = std::chrono::steady_clock::now();
    while((input != 'e') && (strcmp(game.getState().c_str(), "Game Over")) != 0){
        switch(input){
            case 'a':
                break;
            default:
                game.userAction(input);
                break;
        }
        
        auto currentTime = std::chrono::steady_clock::now();
        if (game.getSizeListPiece() % 10 == 0 && !game.getTetriminos().isValid()){
            game.setSpeed(game.getSpeed() * 0.95) ;
            Logger::add("Speed Up");
        }

        if(std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastTime).count() >= game.getSpeed()){
            game.refreshGrid();
            lastTime = currentTime; // Reset timer
        }

        displayer.displayGrid(stdscr, game.getGrid());
        displayer.displayScore(stdscr, game.getPlayers());
        wrefresh(stdscr);   
        input = getch(); //if Nothing == ERR
    }
}