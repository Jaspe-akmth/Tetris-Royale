#pragma once
#include "ncursesw/cursesw.h"
#include <unordered_map>
#include "game.hpp"

class Displayer{
    bool colorless;
    public:
        Displayer(bool colorless);
        void displayGrid(WINDOW* window, Grid grid);
        void displayScore(WINDOW* window, vector<Player> players);
        void displayCombo(WINDOW* window, vector<Player> players);
        void initColors();
        int getColorPair(const string& color);
};