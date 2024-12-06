#include "endlessGame.hpp"
#include "ncursesw/cursesw.h"
#include "displayer.hpp"
#include <locale.h>
#include <string.h>



#include "ncurses.h"
#include "menu.cpp"

int main() {
    Logger::reset();

    setlocale(LC_ALL, "");
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, true);
    nodelay(stdscr, TRUE);
    refresh();

/////////////////////////////////
    int rows = LINES;
    int cols = COLS;

    // Menu window

    std::vector<std::string> gameMenuItem = {"Endless Game", "Duel Game", "Royal Game"};
    std::vector<std::string> friendMenuItem = {"Add friend", "Delete friend"};
    Menu* gameMenu = new Menu("Games", gameMenuItem, stdscr);
    Menu* friendMenu = new Menu("Friend", friendMenuItem, stdscr);
    
    MenuManager menuManager(stdscr);
    menuManager.addMenu(gameMenu);
    menuManager.addMenu(friendMenu);
    
    menuManager.initializeMenus();

    int ch = 1;
    while ((ch = wgetch(stdscr)) != '\n') {
        // Display menu names and highlight the selected one
        menuManager.displayMenuNames();
        // Handle menu navigation based on user input
        menuManager.handleNavigation(ch);
        refresh();

        // Refresh window
        wrefresh(stdscr);

    }

    // Cleanup
    for (auto& menu : menuManager.getMenus()) {
        delete menu;
    }


/////////////////////////////////

    EndlessGame game;
    Displayer displayer;

    displayer.displayGrid(stdscr, game.getGrid());
    wrefresh(stdscr);

    int input;
    auto lastTime = std::chrono::steady_clock::now();
    float speed = 1.5;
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
            speed *= 0.95;
        }

        if(std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastTime).count() >= speed){
            game.refreshGrid();
            lastTime = currentTime; // Reset timer
        }

        displayer.displayGrid(stdscr, game.getGrid());
        displayer.displayScore(stdscr, game.getPlayers());
        wrefresh(stdscr);   
        input = getch(); //if Nothing == ERR
    }

    endwin();
}