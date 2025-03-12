#include <string.h>
#include <ncurses.h>
#include <locale.h>
#include <iostream>
#include "ncursesw/cursesw.h"
#include <memory>  // For std::unique_ptr
#include<SFML/Network.hpp>
#include <typeinfo>
#include <chrono>
#include "../include/endlessGame.hpp"
#include "../include/menuManager.hpp"
#include "../include/displayer.hpp"
#include "../include/chatManager.hpp"
#include "../include/serverConst.hpp"





void closeProgram(){
	endwin();
	exit(0);
}
void initNcurses(){
	setlocale(LC_ALL, "");
	initscr();
	noecho();
	cbreak();
	keypad(stdscr, true);
	refresh();
}

//void getGame(sf::TcpSocket& gameServer, Displayer& displayer, sf::Packet& packet){}
//void startWatcherGame(sf::TcpSocket& gameServer, Displayer& displayer,int idPlayer, int nbPlayer) {}

void startGame(sf::TcpSocket& gameServer, Displayer& displayer, int idPlayer, int nbPlayer, bool isPlayer) {
	displayer.setPlayerNum(idPlayer);
	displayer.initWindowGame(nbPlayer);
	WINDOW* gameWindow;
	if (idPlayer < 0){
		gameWindow = displayer.getWindowsGame()[0];	
	}
	else{
		gameWindow = displayer.getWindowsGame()[idPlayer];
	}
	wtimeout(gameWindow,100);
	curs_set(0);
	char input = ERR;
	bool isT = false;
	while((input = wgetch(gameWindow)) != 'e'){
		sf::Packet packet;
		packet.clear();
		packet << "Get Game";
		gameServer.send(packet);
		packet.clear();
		statusInternetCode requestStatus;
		bool succesOk = false;
		bool isMalusAlreadyTreated = false;
		while(!succesOk){ //maybe use std::dequeue for to stock multiple packets?
			// recevoir les donné
			if (gameServer.receive(packet) == sf::Socket::Done){
				packet >>requestStatus;
				if (requestStatus == statusInternetCode::SUCCESS_OK){
					succesOk = true;
					std::vector<Grid> grids;
					std::vector<int> combos, scores; //TODO Retrieve combo && score in data
					packet >> grids >> combos >> scores;
					// gerer le traitement de donnee
					displayer.displayGame(grids, scores, combos);
					packet.clear();
				}
				else if (requestStatus == statusInternetCode::IS_MALUS){
					gameServer.send(packet);
					packet.clear();
					if (gameServer.receive(packet) == sf::Socket::Done){
						packet.clear();
					}
					Logger::add("Client","dans le premier while");
				}
			}
		}
		succesOk = false;
		if(isPlayer){
			packet << "Give input" << input;
			if (input == 't'){
				isT = true;
			}
			if (isT){
				try {int newInput = std::stoi(std::to_string(input));packet.clear(); isT = false; packet << "Give input" << input << newInput;}
				catch(const std::exception& e){}
			}
			gameServer.send(packet); 
			while(!succesOk){
				if (gameServer.receive(packet) == sf::Socket::Done){
					packet >> requestStatus;
					if(requestStatus == statusInternetCode::SUCCESS_OK){
						succesOk = true; 
					} 
					else if (requestStatus == statusInternetCode::IS_MALUS){
						gameServer.send(packet);
						packet.clear();
						if (gameServer.receive(packet) == sf::Socket::Done){ //TODO maybe a while in the future when a lot of players send the malus
							isMalusAlreadyTreated = true;
							packet.clear();
						}
						Logger::add("Client","dans le deuxième while ");
					}
				}
			}
		}
		packet.clear();
	}
	wclear(gameWindow);
}

void matchmaking(sf::TcpSocket& gameServer, std::string username, Displayer& displayer){
	displayer.initWindowMatchmaking();
	WINDOW* matchmakingWindow = displayer.getMatchmakingWindow();


	statusInternetCode statusCode;
	sf::Packet packet;

	packet.clear();

	if(displayer.askIsPlayer())
		packet << "Be Player";
	else
		packet << "Be Observer";

	packet << username;
	gameServer.send(packet);
	std::string typeUser;
	if (gameServer.receive(packet) != sf::Socket::Done){
		return;
	}
	packet >> statusCode;
	if(statusCode != statusInternetCode::SUCCESS_OK)
		return;
	packet >> typeUser;

	wtimeout(matchmakingWindow,1000);
	std::vector<std::string> players, observers;
	char input = ' ';
	do{
		packet.clear();

		//Take the input
		if(input == '\n')
		{
			packet << "Launch";
		}
		else
		{
			packet << "Get Matchmaking";
		}

		gameServer.send(packet);
		packet.clear();
		sf::Socket::Status status =	gameServer.receive(packet);

		if (status == sf::Socket::Done)
		{
			packet >> statusCode;
			if (statusCode == statusInternetCode::LAUNCH)
			{
				break;
			}
			players.clear();
			observers.clear();
			packet >> players >> observers;	
			displayer.displayMatchmaking(players, observers);
		}
	}while((input = wgetch(matchmakingWindow)));

	int idPlayer;
	packet >> idPlayer;
	delwin(matchmakingWindow); 
	if(typeUser == "Player"){
		startGame(gameServer, displayer, idPlayer, players.size(), true);
	}
	else{
		startGame(gameServer, displayer, -1, players.size(), false);
	}
}

int main(){
	initNcurses();
	sf::TcpSocket serverDB, serverGameController, gameServer;
	std::string currentUsername;
	MenuManager menuManager(stdscr);
	Logger::reset("Client");
	std::vector<std::pair<std::string, std::function<void()>>> gameMenuItem = {
		{"Create Game", [&]()
			{
				std::string typeGame = menuManager.getTypeGame();
				int nbPlayer;

				if(typeGame == "Endless") nbPlayer=1;
				else if(typeGame == "Duel") nbPlayer=2;
				else if(typeGame == "Royal" || typeGame == "Classic") nbPlayer = menuManager.getNumberPlayer();

				sf::Packet packet;
				packet.clear();
				packet << "New Game" << nbPlayer << typeGame;
				serverGameController.send(packet);
				packet.clear();
				if (serverGameController.receive(packet) == sf::Socket::Done){
					statusInternetCode statusCode;
					packet >> statusCode;
					if (statusCode == statusInternetCode::NOT_FOUND){
						Logger::add("Client", "No game Available");
						return;
					}
					else if(statusCode == statusInternetCode::SUCCESS_OK){
						int gamePort, idPlayer;
						packet >> gamePort >> idPlayer;

						sf::Socket::Status status;
						while((status = gameServer.connect("127.0.0.1", gamePort)) != sf::Socket::Done);
						Displayer displayer(true);
						matchmaking(gameServer, currentUsername, displayer);
					}
				}
			}},
		{"Join Game (TBA)", [&]()
			{ 
				sf::Packet packet;
				Displayer displayer(true);
				int port;
				displayer.displayPageOfRequestPort(port);
				packet << "Join Game" << port;
				serverGameController.send(packet);

				packet.clear();

				statusInternetCode statusCode;
				if (serverGameController.receive(packet) != sf::Socket::Done){
					Logger::add("Client", "Server Game Controler Not Running");
					return;
				}
				packet >> statusCode;
				if(statusCode == statusInternetCode::SUCCESS_OK){
					packet >> port;
					gameServer.connect("127.0.0.1", port);
					matchmaking(gameServer, currentUsername, displayer);
				}
			}},
		{"Exit", [](){closeProgram();}}
	}; //TODO add the matchmaking screen
	auto gameMenu = std::make_unique<Menu>("Games", gameMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> friendMenuItem = {
		{
			"Add friend", [&currentUsername, &menuManager, &serverDB]()
			{
				const std::string friendUsername = menuManager.manageFriendsForm();
				sf::Packet friendPacket;
				friendPacket << "New Friend" << currentUsername << friendUsername;
				serverDB.send(friendPacket);
				friendPacket.clear();

				if(serverDB.receive(friendPacket) == sf::Socket::Done){
					statusInternetCode status;
					friendPacket >> status;
					if(status == statusInternetCode::SUCCESS_OK){
						//Do something
					}
					else{
						menuManager.displayError("User does not exist!");
					}
				}
			}
		},
		{
			"Delete friend", [&currentUsername, &menuManager, &serverDB]()
			{
				const std::string friendUsername = menuManager.manageFriendsForm();
				sf::Packet friendPacket;
				friendPacket << "Del Friend" << currentUsername << friendUsername;
				serverDB.send(friendPacket);
				friendPacket.clear();

				if(serverDB.receive(friendPacket) == sf::Socket::Done){
					statusInternetCode status;
					friendPacket >> status;
					if(status == statusInternetCode::SUCCESS_OK){
						//Do something
					}
					else{
						menuManager.displayError("User does not exist!");
					}
				}
			}
		},
		{
			"Friends list", [&currentUsername, &serverDB, &menuManager]()
			{
				sf::Packet packet;
				packet << "Get Friends" << currentUsername;
				serverDB.send(packet);
				sf::Packet responsePacket;
				if (serverDB.receive(responsePacket) == sf::Socket::Done)
				{
					std::vector<std::string> friendsList;
					responsePacket >> friendsList;

					menuManager.displayFriendsList(friendsList); //should be in displayer
				}
				else
				{
					menuManager.displayError("Failed to retrieve friends list.");
				}
			}
		},
		{"Exit", [](){closeProgram();}}
	};
	auto friendMenu = std::make_unique<Menu>("Friend", friendMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> chatMenuItem = {
		{"Chat", [/*&db,*/ /*&currentUser,*/ &serverDB]()
			{
				sf::Packet packet;
				packet << "Get Chat";
				serverDB.send(packet);
			}},
		{"Exit", [](){closeProgram();}}
	};
	auto chatMenu = std::make_unique<Menu>("Chat", chatMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> leaderboardMenuItem = {
            {
                    "Leaderboard", [&serverDB, &menuManager]()
                                   {
                                       sf::Packet packet;
                                       packet << "Get LB";
                                       if (serverDB.send(packet) != sf::Socket::Done)
                                       {
                                           menuManager.displayError("Failed to request leaderboard.");
                                           return;
                                       }

                                       sf::Packet responsePacket;
                                       if (serverDB.receive(responsePacket) != sf::Socket::Done)
                                       {
                                           menuManager.displayError("Failed to receive leaderboard.");
                                           return;
                                       }

                                       std::vector<std::pair<std::string, int>> leaderboard;
                                       while (!responsePacket.endOfPacket())
                                       {
                                           std::string username;
                                           int score;
                                           responsePacket >> username >> score;
                                           leaderboard.emplace_back(username, score);
                                       }

                                       menuManager.displayLeaderboard(leaderboard);
                                   }
            },
            {"Exit", []() { closeProgram(); }}
    };

    auto leaderboardMenu = std::make_unique<Menu>("Leaderboard", leaderboardMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> accountMenuItem = {
		{"Create account", [&menuManager, &serverDB]()
			{
				std::pair<std::string, std::string> usernameAndPassword = menuManager.accountForm();
				sf::Packet packet;
				serverDB.connect("127.0.0.1", DB_SERVER_PORT);
				packet <<"New Account"<< usernameAndPassword.first << usernameAndPassword.second;
				serverDB.send(packet);
				serverDB.disconnect();
			}},
		{"Login account", [&serverGameController, &serverDB, &menuManager, &accountMenuItem, &gameMenu, &friendMenu, &chatMenu, &leaderboardMenu, &currentUsername]()
			{
				serverDB.connect("127.0.0.1", DB_SERVER_PORT);
				std::pair<std::string, std::string> usernameAndPassword = menuManager.accountForm();
				sf::Packet packet;

				packet << "Get Account" << usernameAndPassword.first << usernameAndPassword.second;
				serverDB.send(packet);
				packet.clear();
				if(serverDB.receive(packet) == sf::Socket::Done){
					statusInternetCode statusCode;
					packet >> statusCode;
					if (statusCode == statusInternetCode::SUCCESS_OK){
						serverGameController.connect("127.0.0.1", GAME_CTRL_PORT);
						currentUsername = usernameAndPassword.first;
						menuManager.addMenu(gameMenu.get());
						menuManager.addMenu(friendMenu.get());
						menuManager.addMenu(chatMenu.get());
						menuManager.addMenu(leaderboardMenu.get());
					}
					//Maybe add something in case server is not running
					else{
						serverDB.disconnect();
					}
				}
			}},
		{"Exit", [](){closeProgram();}}
	};
	auto accountMenu = std::make_unique<Menu>("Account", accountMenuItem, stdscr);

	// Add the Account menu initially
	menuManager.addMenu(accountMenu.get());
	menuManager.initializeMenus();

	// Main loop
	int ch = ERR;
	while (true){
		menuManager.displayMenuNames();
		menuManager.handleNavigation(ch);

		wrefresh(stdscr);
		if ((ch = wgetch(stdscr)) == ERR) {
			nodelay(stdscr, FALSE);
		}
	}
}
