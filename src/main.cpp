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

    char input = 'r';
    
    while(true){
        switch(input){
            case 'q':
                game.displayGrid(stdscr);
                mvwaddstr(stdscr, 26, 10, "You pressed q");
                wrefresh(stdscr);
                break;
            case 'a':
                mvwaddstr(stdscr, 26, 10, "You pressed a");
                break;
        }
        input = getch();
    }

    endwin();
    // deallocates memory and ends ncurses



}