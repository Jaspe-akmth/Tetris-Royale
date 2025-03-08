#include <string.h>
#include "ncurses.h"
#include <locale.h>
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


void startWatcherGame(sf::TcpSocket& gameServer, Displayer& displayer,int idPlayer);
void startPlayerGame(sf::TcpSocket& gameServer, Displayer& displayer,int idPlayer);
void matchmaking(sf::TcpSocket& gameServer, int idPlayer, std::string username);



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

void matchmaking(sf::TcpSocket& gameServer, int idPlayer, std::string username){
	Displayer displayer(true, idPlayer);
	displayer.initWindowMatchmaking();
	WINDOW* matchmakingWindow = displayer.getMatchmakingWindow();


	statusInternetCode statusCode;
	sf::Packet packet;

	packet.clear();
	//Should Ask if observer or Player
	packet << "Be Player" << username;
	gameServer.send(packet);
	std::string typeUser = "Player";
	if (gameServer.receive(packet) != sf::Socket::Done){
		return;
	}
	wtimeout(matchmakingWindow,1000);
	while(true){
		packet.clear();

		//Take the input
		if (wgetch(matchmakingWindow) == '\n'){
			packet << "Launch";
		}else{
			packet << "Get Matchmaking";
		}

		gameServer.send(packet);
		packet.clear();
		sf::Socket::Status status =	gameServer.receive(packet);

		if (status == sf::Socket::Done){
			packet >> statusCode;
			if (statusCode == statusInternetCode::LAUNCH){
				break;
			} 
			std::vector<std::string> data;
			data.clear();
			packet >> data;	
			Logger::add("Client", data.size());
			displayer.displayMatchmaking(data);
		}
	}
	Logger::add("Client", "Matchmaking DOne");
	if(typeUser == "Player"){
		startPlayerGame(gameServer, displayer, idPlayer);
	}
	else{
		startWatcherGame(gameServer, displayer, -1);
	}
}

void startWatcherGame(sf::TcpSocket& gameServer, Displayer& displayer,int idPlayer, int nbPlayer) {};

void startPlayerGame(sf::TcpSocket& gameServer, Displayer& displayer,int idPlayer, int nbPlayer) {
	displayer.initWindowGame(nbPlayer);
	Logger::add("Client", idPlayer);
	WINDOW* gameWindow = displayer.getWindowsGame()[idPlayer];
	wtimeout(gameWindow,500);
	
	Logger::add("Client", "Before game loop");

	while(wgetch(stdscr) != 'e'){
		sf::Packet packet;
		packet.clear();
		packet << "Get Game";
		gameServer.send(packet);
		packet.clear();
		sf::Socket::Status serverStatus = gameServer.receive(packet);
		statusInternetCode requestStatus;
		if (serverStatus == sf::Socket::Done) {
			// recevoir les donné
            packet >>requestStatus;
			if (requestStatus == statusInternetCode::SUCCESS_OK){
                std::vector<Grid> grids;
                int combo, score; //TODO Retrieve combo && score in data
                packet >> grids >> combo >> score;
                // gerer le traitement de donnee
                displayer.displayGame(grids, score, combo);
                int input;
                wscanw(gameWindow, "%d", &input);
				Logger::add("Client", "it's a input" + std::to_string(input));
                sf::Packet sendPacket;
				sendPacket.clear();
                sendPacket << "Give input" << input;
                gameServer.send(sendPacket);
            }
		} else if (serverStatus == sf::Socket::Disconnected) {
			// Gérer la déconnexion
			break;
		} else {
			// Gérer les autres erreurs
			break;
		}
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
						Logger::add("Client", "est ce le bonne id:? " + std::to_string(idPlayer));
						Logger::add("Client", "Trying Port :", ' '); 
						Logger::add("Client", gamePort);

						Logger::add("Client", "Connecting to gameServer");
						sf::Socket::Status status;
						while((status = gameServer.connect("127.0.0.1", gamePort)) != sf::Socket::Done)
							Logger::add("Client", status);
						Logger::add("Client", status);

						matchmaking(gameServer, idPlayer, currentUsername);
					}
				}
			}},
		/*{"Join Game (TBA)", [&]()
		  { 
		  sf::Packet packet;
		  packet << "Join Game";
		  serverGameController.send(packet);
		  packet.clear();
		  statusInternetCode statusCode;
		  if (serverGameController.receive(packet) != sf::Socket::Done){
		  packet >> statusCode;
		  if (statusCode == statusInternetCode::NOT_FOUND){
		  Logger::add("Client", "No game Available");
		  return;
		  }
		  }
		  packet.clear();
		  while(true){
		  packet.clear();
		  packet << "Get Matchmaking";
		  serverGameController.send(packet);
		  packet.clear();
		  if (serverGameController.receive(packet) == sf::Socket::Done){
		  packet >> statusCode;
		  std::string request;
		  packet >> request;
		  if (request == "gridsOfGames is not empty"){
		  break;
		  }
		  std::vector<std::string> data;
		  while(!packet.endOfPacket()){
		  std::string temp;
		  packet >> temp;
		  data.push_back(temp);
		  }
		  menuManager.matchmaking(data);   
		  }
		//TODO check if the packet contains more than the data but also grid, in that case retrieves the dataGrid and break the while for start the game 
		}
		std::vector<Grid> grids;
		//extract grids
		while(!packet.endOfPacket()){
		Grid temp;
		packet >> temp;
		grids.push_back(temp);
		}
		Displayer displayer(false, 0);
		game(serverGameController, stdscr, displayer, grids, 0);
		}},*/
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
		{"Leaderboard", [/*&db,*/ &serverDB]()
			{
				sf::Packet packet;
				packet << "Get LB";
				serverDB.send(packet);
			}},
		{"Exit", [](){closeProgram();}}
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
