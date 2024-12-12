#pragma once
#include "ncursesw/cursesw.h"
#include <unordered_map>
#include "game.hpp"

class Displayer{
    bool colorless;
    public:
        Displayer(bool colorless);
        void displayGrid(WINDOW* window, const Grid& grid);
        void displayScore(WINDOW* window, const std::vector<Player>& players);
        void displayCombo(WINDOW* window, const std::vector<Player>& players);
        void initColors();
        int getColorPair(const std::string& color);
};