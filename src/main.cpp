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
    
    while(input != 'q'){
        switch(input){
            case 'a':
                game.displayGrid(stdscr);
                mvwaddstr(stdscr, 26, 10, "You pressed q");
                break;
        }
        wrefresh(stdscr);   
        input = getch();
    }

    endwin();
    // deallocates memory and ends ncurses



}