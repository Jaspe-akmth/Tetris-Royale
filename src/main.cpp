#include "game.hpp"
#include "ncursesw/cursesw.h"
#include <locale.h>

int main() {
    Logger::getLogger() -> reset();

    setlocale(LC_ALL, "");
    initscr();
    noecho();
    cbreak();
    refresh();
    nodelay(stdscr, TRUE);

    Game game;
    
    game.displayGrid(stdscr);
    wrefresh(stdscr);

    char input = ' ';
    auto lastTime = std::chrono::steady_clock::now();

    while(input != 'm'){
        switch(input){
            case 'a':
                break;
            default:
                game.userAction(input);
                break;
        }
        
        auto currentTime = std::chrono::steady_clock::now();

        if(std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastTime).count() >= 1.5){
            game.refreshGrid(); 
            lastTime = currentTime; // Reset timer
        }

        game.displayGrid(stdscr);
        wrefresh(stdscr);   
        input = getch(); //if Nothing == ERR
    }

    endwin();
}