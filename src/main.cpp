#include "endlessGame.hpp"
#include "ncursesw/cursesw.h"
#include "displayer.hpp"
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