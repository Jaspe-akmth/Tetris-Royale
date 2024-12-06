#include "displayer.hpp"

void Displayer::displayGrid(WINDOW* window, Grid grid) {    
    for(int y=0; y < grid.getHeight(); y++){
        for(int x=0; x < grid.getWidth(); x++){
            if(grid.getGrid()[y][x].getIsPiece())
                mvwaddwstr(window, y+1, (x+1)*2, L"██"); //+1 due to the box function who draw a line in 0
            else 
                mvwaddstr(window, y+1, (x+1)*2, "  ");
        }
    }
}

void Displayer::displayScore(WINDOW* window, vector<Player> players){
    int x = 0;
    int y = 25;
    for (Player player: players){
        mvwaddstr(window, y, x, "score: ");
        mvwaddstr(window, y++, x + 8, to_string(player.getScore()).c_str());
    }
}

void Displayer::displayCombo(WINDOW *window, vector<Player> players){
    int x = 13;
    int y = 25;
    for (Player player: players){
        mvwaddstr(window, y, x, "Combo: ");
        mvwaddstr(window, y++, x + 8, to_string(player.getCombo()).c_str());
    }
}
