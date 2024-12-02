#include "game.hpp"
#include "ncursesw/cursesw.h"
#include <locale.h>
#include <string.h>

int main() {
    Logger::reset();

    setlocale(LC_ALL, "");
    initscr();
    noecho();
    cbreak();
    refresh();
    nodelay(stdscr, TRUE);

    Game game;
    
    game.displayGrid(stdscr);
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

        game.displayGrid(stdscr);
        game.displayScore(stdscr);
        wrefresh(stdscr);   
        input = getch(); //if Nothing == ERR
    }

    endwin();
}