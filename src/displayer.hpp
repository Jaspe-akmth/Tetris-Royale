#pragma once
#include "ncursesw/cursesw.h"
#include "game.hpp"

class Displayer{
    public:
        Displayer();
        void displayGrid(WINDOW* window, Grid grid);
        void displayScore(WINDOW* window, vector<Player> players);
        void displayCombo(WINDOW* window, vector<Player> players);
        void initColors();
        int getColorPair(const string& color);
};