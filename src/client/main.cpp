#include <string.h>
#include "ncurses.h"
#include <locale.h>
#include "ncursesw/cursesw.h"
#include <memory>  // For std::unique_ptr
#include<SFML/Network.hpp>
#include <typeinfo>

#include "../include/window.hpp"
#include "../include/endlessGame.hpp"
#include "../include/menuManager.hpp"
#include "../include/displayer.hpp"
#include "../include/bdd.hpp"
#include "../include/chatManager.hpp"


void closeProgram(){
	endwin();
	exit(0);
}

void game(){ //TODO Need A better name
	while(server.receive()){//TODO Need to handle receiveing
		displayer.display(grid, score, combo);
		int input;
		wscanw(playersWin, "%d", &input);
		server.send(input);
	}
}

int main(){
	AccountManager accountManager(db); // Assume AccountManager handles logged-in user info
	User* currentUser = nullptr; // Pointer to store the current user

	sf::TcpSocket server;

	MenuManager menuManager(stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> gameMenuItem = {
		{"Create Game", [&](){
			int nbPlayer = menuManager.getNumberPlayer();//TODO
			std::string typeGame = menuManagergetTypeGame();//TODO
								 
			server.send("Create Game, " + std::to_string(nbPlayer) + ", " + typeGame);
			
			}
		},
		{"Join Game (TBA)", [](){ Logger::add("Joining multiplayer game... (TBA)\n"); }},
		{"Exit", [](){ closeProgram();}}
	};
	auto gameMenu = std::make_unique<Menu>("Games", gameMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> friendMenuItem = {
		{"Add friend", [&currentUser](){server.send("New Friend")}}, //TODO
		{"Delete friend", [&currentUser](){server.send("Del Friend"}}, //TODO
		{"Friends list", [&currentUser](){server.send("List Friend")}},//TODO
		{"Exit", [](){closeProgram();}}
	};
	auto friendMenu = std::make_unique<Menu>("Friend", friendMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> chatMenuItem = {
		{"Chat", [&db, &clientSocket, &currentUser](){server.send("Get Chat")}},
		{"Exit", [](){closeProgram();}}
	};
	auto chatMenu = std::make_unique<Menu>("Chat", chatMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> leaderboardMenuItem = {
		{"Leaderboard", [&db](){server.send("Get LB")}},
		{"Exit", [](){closeProgram();}}
	};
	auto leaderboardMenu = std::make_unique<Menu>("Leaderboard", leaderboardMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> accountMenuItem = {
		{"Create account", [&accountManager](){server.send("New Account"}},
		{"Login account", [&](){
			server.connect("127.0.0.1", 5000);
			server.send("Get Account");
			menuManager.addMenu(accountMenu.get());
			menuManager.addMenu(gameMenu.get());
			menuManager.addMenu(friendMenu.get());
			menuManager.addMenu(chatMenu.get());
			menuManager.addMenu(leaderboardMenu.get());
			}
		},
		{"Exit", [](){closeProgram();}}
	};
	auto accountMenu = std::make_unique<Menu>("Account", accountMenuItem, stdscr);

	// Add the Account menu initially
	menuManager.addMenu(accountMenu.get());
	menuManager.initializeMenus();
	
	// Main loop
	int ch = ERR;
	while (true) {
		menuManager.displayMenuNames();
		menuManager.handleNavigation(ch);

		wrefresh(stdscr);
		if ((ch = wgetch(stdscr)) == ERR) {
			nodelay(stdscr, FALSE);
		}
	}
}
