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

template <typename T>
void addLogs(const T& data, const char end='\n'){
	Logger::add("Client", std::chrono::system_clock::now(), ' ');
	Logger::add("Client", data, end);
}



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


void startGame(sf::TcpSocket& gameServer, Displayer& displayer, int idPlayer, int nbPlayer, bool isPlayer) {
	displayer.setPlayerNum(idPlayer);
	displayer.initWindowGame(nbPlayer);
	WINDOW* gameWindow;

	if (idPlayer < 0)
	{
		gameWindow = displayer.getWindowsGame()[0];	
	}
	else
	{
		gameWindow = displayer.getWindowsGame()[idPlayer];
	}
	wtimeout(gameWindow,50);
	curs_set(0);
	char input = ERR;
	bool isT = false;
	while((input = wgetch(gameWindow)) != 'e')
	{
		//addLogs("Début de loop");
		sf::Packet packet;
		packet.clear();
		packet << "Get Game";
		addLogs("Envoie Get Game");
		gameServer.send(packet);
		packet.clear();
		// Réception Données
		StatusInternetCode requestStatus;
		if (gameServer.receive(packet) == sf::Socket::Done)
		{
			addLogs("A reçu les donnée");
			packet >>requestStatus;
			if (requestStatus == StatusInternetCode::SUCCESS_OK)
			{
				addLogs("Internet Status OK");
				std::vector<Grid> grids;
				std::vector<int> combos, scores; //TODO Retrieve combo && score in data
				packet >> grids >> combos >> scores;
				addLogs("Fin de décharge grid, combo, score");
				// gerer le traitement de donnee
				displayer.displayGame(grids, scores, combos);
				packet.clear();
			}
		}
		//Envoi Données
		if(isPlayer)
		{
			//addLogs("Envoi les donnée");
			packet << "Give input" << input;
			/*if (input == 't')
			{
				isT = true;
			}
			if (isT)
			{
				try {int newInput = std::stoi(std::to_string(input));packet.clear(); isT = false; packet << "Give input" << input << newInput;}
				catch(const std::exception& e){}
			}*/
			//addLogs("Envoie Give Input");
			gameServer.send(packet); 
			if (gameServer.receive(packet) == sf::Socket::Done){
				packet >> requestStatus;
				if (requestStatus == StatusInternetCode::END_OF_GAME){
					gameServer.disconnect();
					return;
				}
			}
			addLogs("a envoyé alors qu'il ne pouvait pas");
		}
		packet.clear();
	}
	wclear(gameWindow);
}

void matchmaking(sf::TcpSocket& gameServer, std::string username, Displayer& displayer){
	displayer.initWindowMatchmaking();
	WINDOW* matchmakingWindow = displayer.getMatchmakingWindow();


	StatusInternetCode statusCode;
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
	if(statusCode != StatusInternetCode::SUCCESS_OK)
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
			if (statusCode == StatusInternetCode::LAUNCH)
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
					StatusInternetCode statusCode;
					packet >> statusCode;
					if (statusCode == StatusInternetCode::NOT_FOUND){
						addLogs("No game Available");
						return;
					}
					else if(statusCode == StatusInternetCode::SUCCESS_OK){
						int gamePort, idPlayer;
						packet >> gamePort >> idPlayer;

						sf::Socket::Status status;
						while((status = gameServer.connect("127.0.0.1", gamePort)) != sf::Socket::Done);
						Displayer displayer(true);
						matchmaking(gameServer, currentUsername, displayer);
						curs_set(1);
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

				StatusInternetCode statusCode;
				if (serverGameController.receive(packet) != sf::Socket::Done){
					addLogs("Server Game Controler Not Running");
					return;
				}
				packet >> statusCode;
				if(statusCode == StatusInternetCode::SUCCESS_OK){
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
					StatusInternetCode status;
					friendPacket >> status;
					if(status == StatusInternetCode::SUCCESS_OK){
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
					StatusInternetCode status;
					friendPacket >> status;
					if(status == StatusInternetCode::SUCCESS_OK){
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
					StatusInternetCode statusCode;
					packet >> statusCode;
					if (statusCode == StatusInternetCode::SUCCESS_OK){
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
