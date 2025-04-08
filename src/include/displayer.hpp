#pragma once

#include <unordered_map>

#include "ncursesw/cursesw.h"

#include "grid.hpp"

class Displayer{
        bool colorless;
		std::vector<WINDOW*> windowsGame;
		WINDOW* matchmakingWindow;
		WINDOW* pageOfRequestPort = newwin(20, 60, 5, 5);
		int playerNum;
    public:
        Displayer(bool colorless);
        
        void displayGrid(WINDOW* window, Grid& grid, bool playerNum, bool targetId);
        void displayHUD(WINDOW* window, int score, int combo);
        void initColors();
		void initWindowGame(int nbPlayer);
		void initWindowMatchmaking();
		std::vector<WINDOW*> getWindowsGame();
		WINDOW* getWindowMatchmaking(int i); 
        int getColorPair(const std::string& color);
		void displayGame(std::vector<Grid>& grids, std::vector<int> score, std::vector<int> combo, int targetId, bool isFlashed);
        void displayMatchmaking(std::vector<std::string> usernamesPlayers, std::vector<std::string> usernamesObservers, int gamePort);
		void displayPageOfRequestPort(int& port);
		WINDOW* getMatchmakingWindow();
		void setPlayerNum(int newPlayerNum);
		bool askIsPlayer();
		void initWindowChat();
		WINDOW* getChatWindow();
		WINDOW* chatWindow = nullptr;
};
