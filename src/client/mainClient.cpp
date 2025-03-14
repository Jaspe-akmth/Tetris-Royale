#include <string.h>
#include <ncurses.h>
#include <locale.h>
#include <iostream>
#include <unistd.h>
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
#include "../include/gameConst.hpp"




template <typename T>
void addLogs(const T& data, const char end='\n'){
	//Logger::add("Client", std::chrono::system_clock::now(), ' ');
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

void startGame(sf::TcpSocket& gameServer, sf::TcpSocket& serverDB, Displayer& displayer, int idPlayer, int nbPlayer, bool isPlayer, TypeGameId typeGame, std::string username){
	displayer.setPlayerNum(idPlayer);
	displayer.initWindowGame(nbPlayer);
	WINDOW* gameWindow;

	int targetId = 0; //shouldn't exists but ...
	int score = 0;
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
	while((input = wgetch(gameWindow)) != 'e')
	{
		sf::Packet packet;
		packet.clear();
		packet << "Get Game";
		gameServer.send(packet);
		packet.clear();
		// Réception Données
		StatusInternetCode requestStatus;
		if (gameServer.receive(packet) == sf::Socket::Done)
		{
			packet >>requestStatus;
			if (requestStatus == StatusInternetCode::SUCCESS_OK)
			{
				std::vector<Grid> grids;
				std::vector<int> combos, scores; //TODO Retrieve combo && score in data
				packet >> grids >> combos >> scores;
				score = scores[idPlayer]; //Not always 0
				// gerer le traitement de donnee
				displayer.displayGame(grids, scores, combos, targetId);
				packet.clear();
			}
		}
		//Envoi Données
		if(isPlayer)
		{
			packet.clear();
			packet << "Give input" << input;
			gameServer.send(packet);
			if (gameServer.receive(packet) == sf::Socket::Done){
				packet >> requestStatus;
				if (requestStatus == StatusInternetCode::END_OF_GAME){
					gameServer.disconnect();
					return;
				}
			}
			packet.clear();
			if(typeGame == TypeGameId::Royal){
				addLogs("Detect tha RoyalGame");
				if(input == 'n'){
					addLogs("Switch Target:");
					addLogs("Prec target:", ' ');

					addLogs(targetId);
					targetId++;
					targetId %= nbPlayer;

					addLogs("New target:", ' ');
					addLogs(targetId);
				}
				if(input == 'p'){
					addLogs("Switch Target:");
					addLogs("Prec target:", ' ');

					addLogs(targetId);
					targetId--;
					targetId %= nbPlayer;

					addLogs("New target:", ' ');
					addLogs(targetId);
				}
				if(input == '1'){
					addLogs("Envoi Power INVERT_CTRL");
					packet << "Execute Power" << targetId << Power::INVERT_CTRL;
				}
				if(input == '2'){
					addLogs("Envoi Power BLOCK_CTRL");
					packet << "Execute Power" << targetId << Power::BLOCK_CTRL;
				}
				if(input == '3'){
					addLogs("Envoi Power INCR_SPEED");
					packet << "Execute Power" << targetId << Power::INCR_SPEED;
				}
				if(input == '4'){
					addLogs("Envoi Power LIGHTNING");
					packet << "Execute Power" << targetId << Power::LIGHTNING;
				}
				if(input == '5'){
					addLogs("Envoi Power FLASH");
					packet << "Execute Power" << targetId << Power::FLASH;
				}
				//BONUS
				if(input == '6'){
					addLogs("Envoi Power TRANSFORM_PIECES");
					packet << "Execute Power" << idPlayer << Power::TRANSFORM_PIECES;
				}
				if(input == '7'){
					addLogs("Envoi Power DECR_SPEED");
					packet << "Execute Power" << idPlayer << Power::DECR_SPEED;
				}
				gameServer.send(packet);
				packet.clear();
				gameServer.receive(packet);
			}
			else if(typeGame == TypeGameId::Classic){
				packet.clear();
				packet << "Execute Power" << idPlayer << Power::ADD_ROW;
				gameServer.send(packet);
				packet.clear();
				gameServer.receive(packet);

			}
		}
		packet.clear();
	}
	if (nbPlayer == 1){
        sf::Packet updatePacket;
        updatePacket << "Update score for LB" << username << score;
        serverDB.send(updatePacket);
        usleep(100 * 1000);
    }
	wclear(gameWindow);
}

void matchmaking(sf::TcpSocket& gameServer, sf::TcpSocket& serverDB, std::string username, Displayer& displayer){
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
	TypeGameId typeGame;
	if (gameServer.receive(packet) != sf::Socket::Done){
		return;
	}
	packet >> statusCode;
	if(statusCode != StatusInternetCode::SUCCESS_OK)
		return;
	packet >> typeUser >> typeGame;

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
		startGame(gameServer, serverDB, displayer, idPlayer, players.size(), true, typeGame, username);
	}
	else{
		startGame(gameServer, serverDB, displayer, -1, players.size(), false, typeGame, username);
	}
}

int main(int argc, const char* argv[]){
	initNcurses();
	sf::TcpSocket serverDB, serverGameController, gameServer;
	std::string currentUsername;
	MenuManager menuManager(stdscr);
	Logger::reset("Client");
	bool colorless;
	for (int i = 1; i < argc; ++i) { // Start at 1 since argv[0] is the program name
		std::string arg = argv[i];
		if (arg == "--colorless") {
			colorless = true;
		}
	}


	Displayer displayer(colorless);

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
						matchmaking(gameServer, serverDB, currentUsername, displayer);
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
						matchmaking(gameServer, serverDB, currentUsername, displayer);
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
						menuManager.displayMessage("Successfully added " + friendUsername + "!");

					} else {
						if (status == StatusInternetCode::BAD_REQUEST){
							menuManager.displayMessage("Username already added in friends list !");
						} else {
							menuManager.displayMessage("Username does not exist!");
						}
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
						menuManager.displayMessage("Successfully deleted " + friendUsername + "!");
					} else {
						if (status == StatusInternetCode::BAD_REQUEST){
							menuManager.displayMessage("Username not found in friends list !");
						} else {
							menuManager.displayMessage("Username does not exist!");
						}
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

				int attempts = 3;
				while (attempts-- > 0) {
					if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0){
						break;
					}
				}
				std::vector<std::string> friendsList;
				responsePacket >> friendsList;
				menuManager.displayFriendsList(friendsList); //should be in displayer

			}
		},
		{"Exit", [](){closeProgram();}}
	};
	auto friendMenu = std::make_unique<Menu>("Friend", friendMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> chatMenuItem = {

		{"Send Message", [&currentUsername, &serverDB, &menuManager] () 
			{
				std::string sender = currentUsername;
				std::string message = menuManager.displayChatInput();
				if (message.empty()) return; // Ne rien envoyer si l'utilisateur a annulé ou n'a rien tapé


				sf::Packet sendPacket;
				sendPacket << "Send Message" << sender << message;

				serverDB.send(sendPacket);

				// Vérification de la réponse du serveur
				sf::Packet responsePacket;
				int attempts = 3;
				while (attempts-- > 0) {
					if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
						break;
					}
				}

				menuManager.displayMessage("Message sent!");

			}}, {"Exit", []() { closeProgram(); }}
	};

	auto chatMenu = std::make_unique<Menu>("Chat", chatMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> leaderboardMenuItem = {
            {
                    "Leaderboard", [&serverDB, &menuManager]()
                                   {
                                       sf::Packet packet;
                                       packet << "Get LB";
                                       if (serverDB.send(packet) != sf::Socket::Done) {
                                           menuManager.displayMessage("Failed to request leaderboard.");
                                           return;
                                       }

                                       sf::Packet responsePacket;
                                       int attempts = 3;
                                       while (attempts-- > 0) {
                                           if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
                                               break;
                                           }
                                       }
                                       std::vector<std::pair<std::string, int>> leaderboard;

                                       while (!responsePacket.endOfPacket()) {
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
						menuManager.startChatThread(serverDB, menuManager);
					}
					//Maybe add something in case server is not running
					else{

						mvprintw(12, 18, "Login failed. Please check your username and password.");
						wrefresh(stdscr);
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
	menuManager.stopChatThread();

}


