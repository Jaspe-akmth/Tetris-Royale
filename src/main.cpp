#include "endlessGame.hpp"
#include "ncursesw/cursesw.h"
#include "displayer.hpp"
#include <locale.h>
#include <string.h>



#include "ncurses.h"
#include "menuManager.hpp"


void closeProgram(MenuManager menuManager){
    for (auto& menu : menuManager.getMenus())
        delete menu;
    endwin();
    exit(0);
}
template<typename T>
void startingGame(){

    T game;
    Displayer displayer;

    displayer.displayGrid(stdscr, game.getGrid());
    wrefresh(stdscr);

    int input;
    while((input != 'e') && (strcmp(game.getState().c_str(), "Game Over")) != 0){
        switch(input){
            case 'a':
                break;
            default:
                game.userAction(input);
                break;
        }
    
        game.refreshGrid();
    
        displayer.displayGrid(stdscr, game.getGrid());
        displayer.displayScore(stdscr, game.getPlayers());
        displayer.displayCombo(stdscr, game.getPlayers());
        wrefresh(stdscr);   
        input = getch(); //if Nothing == ERR
    }
}

void initNcurses(){
    setlocale(LC_ALL, "");
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, true);
    nodelay(stdscr, FALSE);
    refresh();
}

int main() {
    Logger::reset();
    initNcurses();
    
    
    MenuManager menuManager(stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> gameMenuItem = { {"Endless Game", []{wclear(stdscr);nodelay(stdscr, TRUE);startingGame<EndlessGame>();wclear(stdscr);}}, 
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