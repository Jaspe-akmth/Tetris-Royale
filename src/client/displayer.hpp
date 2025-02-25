#pragma once

#include <unordered_map>

#include "ncursesw/cursesw.h"

#include "game.hpp"

class Displayer{
        bool colorless;
		std::vector<WINDOW*> windows;
		int playerNum;
    public:
        Displayer(bool colorless, int playerNum);
        
        void displayGrid(WINDOW* window, const Grid& grid);
        void displayHUD(WINDOW* window, const Player& player);
        void initColors();
		void initWindow();
		std::vector<WINDOW*> getWindows();
		WINDOW* getWindow(int i); 
        int getColorPair(const std::string& color);
		void display(const std::vector<Grid>& grids, const std::vector<Player>& players);
};
