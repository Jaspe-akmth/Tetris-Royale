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
    
    while(input != 'q'){
        switch(input){
            case 'a':
                mvwaddstr(stdscr, 26, 10, "You pressed a Button that does nothing");
                break;
            default:
                game.userAction(input);
                mvwaddstr(stdscr, 26, 10, "You pressed a user actions button :   ");
                mvwaddch(stdscr, 27, 10, input);
                break;
        }
        game.displayGrid(stdscr);
        wrefresh(stdscr);   
        input = getch();
    }

    endwin();
    // deallocates memory and ends ncurses



}