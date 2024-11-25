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
    getch();
    endwin();
    // deallocates memory and ends ncurses



}