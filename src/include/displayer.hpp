#pragma once

#include <unordered_map>

#include "ncursesw/cursesw.h"

#include "grid.hpp"

class Displayer{
        bool colorless;
		std::vector<WINDOW*> windowsGame;
		WINDOW* matchmakingWindow;
		int playerNum;
    public:
        Displayer(bool colorless, int playerNum);
        
        void displayGrid(WINDOW* window, const Grid& grid);
        void displayHUD(WINDOW* window, int score, int combo);
        void initColors();
		void initWindowGame();
		void initWindowMatchmaking();
		std::vector<WINDOW*> getWindows();
		WINDOW* getWindow(int i); 
        int getColorPair(const std::string& color);
		void display(const std::vector<Grid>& grids, int score, int combo);
        void matchmaking(std::vector<std::string> usernames);
		WINDOW* getMatchmakingWindow();
};
