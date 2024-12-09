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
void startingGame(bool colorless){

    T game;
    Displayer displayer(colorless);    
    WINDOW* window = newwin(30, 23, 3, 5);
    
    keypad(window, true);
    nodelay(window, TRUE);

    box(derwin(window, 22, 23, 0, 0), 0, 0);
    displayer.displayGrid(window, game.getGrid());
    wrefresh(window);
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
    
        displayer.displayGrid(window, game.getGrid());
        displayer.displayScore(window, game.getPlayers());
        displayer.displayCombo(window, game.getPlayers());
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

    std::vector<std::pair<std::string, std::function<void()>>> gameMenuItem = { {"Endless Game", [&]{wclear(stdscr);nodelay(stdscr, TRUE);startingGame<EndlessGame>(colorless);wclear(stdscr);}}, 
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