#include "game.hpp"
#include "ncursesw/cursesw.h"
#include <locale.h>

int main() {
    setlocale(LC_ALL, "");
    initscr();
    noecho();
    cbreak();
    refresh();
    
    Game game;
    
    game.displayGrid(stdscr);
    wrefresh(stdscr);

    char input = ' ';
    
    while(input != 'm'){
        switch(input){
            case 'a':
                break;
            default:
                game.userAction(input);
                break;
        }



        game.displayGrid(stdscr);
        wrefresh(stdscr);   
        input = getch();
    }

    endwin();
    // deallocates memory and ends ncurses


}