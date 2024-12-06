#pragma once
#include "ncursesw/cursesw.h"
#include "game.hpp"

class Displayer{
    public:
        void displayGrid(WINDOW* window, Grid grid);
        void displayScore(WINDOW* window, vector<Player> players);
        void displayCombo(WINDOW* window, vector<Player> players);
};