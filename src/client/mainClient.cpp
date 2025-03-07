#include <string.h>
#include "ncurses.h"
#include <locale.h>
#include "ncursesw/cursesw.h"
#include <memory>  // For std::unique_ptr
#include<SFML/Network.hpp>
#include <typeinfo>

#include "../include/accountManager.hpp"
#include "../include/endlessGame.hpp"
#include "../include/menuManager.hpp"
#include "../include/displayer.hpp"
#include "../include/bdd.hpp"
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

void matchmaking(sf::TcpSocket& gameServer, Displayer& displayer){
	displayer.initWindowMatchmaking();
	WINDOW* matchmakingWindow = displayer.getMatchmakingWindow();
	
    statusInternetCode statusCode;
    sf::Packet packet;

	wtimeout(matchmakingWindow,250);
    while(true){
        packet.clear();

		//Take the input
        if (wgetch(matchmakingWindow) == '\n'){
            packet << "Launch";
        }else{
        	packet << "Get Matchmaking";
		}
		Logger::add("Client", "Send request to server");

        gameServer.send(packet);
        packet.clear();
		sf::Socket::Status status =	gameServer.receive(packet);
		Logger::add("Client", status);

        if (status == sf::Socket::Done){
            packet >> statusCode;
            if (statusCode == statusInternetCode::LAUNCH){
                break;
            } 
            Logger::add("Client", "avant chargement data");
            std::vector<std::string> data;
            //while(!packet.endOfPacket()){ // should be overload of <</>>
            //    std::string temp;
            //    packet >> temp;
            //    data.push_back(temp);
            //}

			packet >> data;	

			Logger::add("Client", "Display Data");
        	displayer.matchmaking(data);
            Logger::add("Client", "après chargement data");
        }
    }
    packet.clear();
    // packet << "get Grids";
    // gameServer.send(packet);
    // packet >> statusCode;
    // std::string request;
    // packet >> request;
    // if (gameServer.receive(packet) == sf::Socket::Done){
    //     Logger::add("Client", "avant chargement grids");
    //     std::vector<Grid> grids;
    //     while (!packet.endOfPacket()){
    //         Grid temp;
    //         Logger::add("Client", "pendant chargement grids");
    //         packet >> temp;
    //         grids.push_back(temp);   
    //     }
    //     Logger::add("Client", "après chargement grids");
    //     game(gameServer, stdscr, displayer, grids, 0);
    // }

}

void game(sf::TcpSocket& serverGame,int nbPlayer) {
	Displayer displayer(true, nbPlayer);
    matchmaking(serverGame, displayer);
    /*while(wgetch(stdscr) != 'e'){//TODO Need to handle receiveing
		sf::Packet packet;
        sf::Socket::Status status = serverGame.receive(packet);
		if (status == sf::Socket::Done) {
            // recevoir les donné
            std::string data;
			int combo, score; //TODO Retrieve combo && score in data
            packet >> data >> combo >> score;
            // gerer le traitement de donnee
            Logger::add("Client", "avant display Grids");
            displayer.display(grids, score, combo);
            Logger::add("Client", "après display Grids");
            int input;
            Logger::add("Client", "avant wscanw");
            //wscanw(playersWin, "%d", &input);
            Logger::add("Client", "après wscanw");
            sf::Packet sendPacket;
            sendPacket << input;
            serverGame.send(sendPacket);
        } else if (status == sf::Socket::Disconnected) {
            // Gérer la déconnexion
            break;
        } else {
            // Gérer les autres erreurs
            break;
        }
	}*/
}

int main(){
	//DatabaseManager db("database_name"); //voir //KEEP FOR MERGING
	//AccountManager accountManager(db); // Assume AccountManager handles logged-in user info//KEEP FOR MERGING
	// User* currentUser = nullptr; // Pointer to store the current user//KEEP FOR MERGING
	initNcurses();
	sf::TcpSocket serverDB, serverGameController, gameServer;

	MenuManager menuManager(stdscr);
	Logger::reset("Client");
	std::vector<std::pair<std::string, std::function<void()>>> gameMenuItem = {
		{"Create Game", [&](){
            std::string typeGame = menuManager.getTypeGame();
            int nbPlayer;
			if(typeGame == "Endless") nbPlayer=1;
			else if(typeGame == "Duel") nbPlayer=2;
			else if(typeGame == "Royal" || typeGame == "Classic") nbPlayer = menuManager.getNumberPlayer();
			sf::Packet packet;
            packet << "New Game" << std::to_string(nbPlayer) << typeGame;
            serverGameController.send(packet);
            packet.clear();
            statusInternetCode statusCode;
            if (serverGameController.receive(packet) == sf::Socket::Done){
                packet >> statusCode;
                if (statusCode == statusInternetCode::NOT_FOUND){
                    Logger::add("Client", "No game Available");
                    return;
                }
				else if(statusCode == statusInternetCode::SUCCESS_OK){
					int gamePort;
					packet >> gamePort;

					Logger::add("Client", "Trying Port :", ' '); 
					Logger::add("Client", gamePort);

					Logger::add("Client", "Connecting to gameServer");
					sf::Socket::Status status;
					while((status = gameServer.connect("127.0.0.1", gamePort)) != sf::Socket::Done)
					Logger::add("Client", status);

					game(gameServer, nbPlayer);
				}
            }
		}},
		/*{"Join Game (TBA)", [&](){ 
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
		{"Add friend", [/*&currentUser,*/ &serverDB](){
            sf::Packet packet;
            packet << "New Friend";
            serverDB.send(packet);
        }},
        {"Delete friend", [/*&currentUser,*/ &serverDB](){
            sf::Packet packet;
            packet << "Del Friend";
            serverDB.send(packet);
        }},
        {"Friends list", [/*&currentUser,*/ &serverDB](){
            sf::Packet packet;
            packet << "List Friend";
            serverDB.send(packet);
        }},
        {"Exit", [](){closeProgram();}}
	};
	auto friendMenu = std::make_unique<Menu>("Friend", friendMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> chatMenuItem = {
		{"Chat", [/*&db,*/ /*&currentUser,*/ &serverDB](){
            sf::Packet packet;
            packet << "Get Chat";
            serverDB.send(packet);
        }},
        {"Exit", [](){closeProgram();}}
	};
	auto chatMenu = std::make_unique<Menu>("Chat", chatMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> leaderboardMenuItem = {
		{"Leaderboard", [/*&db,*/ &serverDB](){
            sf::Packet packet;
            packet << "Get LB";
            serverDB.send(packet);
        }},
        {"Exit", [](){closeProgram();}}
	};
	auto leaderboardMenu = std::make_unique<Menu>("Leaderboard", leaderboardMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> accountMenuItem = {
		{"Create account", [&menuManager, &serverDB](){
            std::pair<std::string, std::string> usernameAndPassword = menuManager.accountForm();
            sf::Packet packet;
            serverDB.connect("127.0.0.1", DB_SERVER_PORT);
            packet <<"New Account"<< usernameAndPassword.first << usernameAndPassword.second;
            serverDB.send(packet);
            serverDB.disconnect();
        }},
		{"Login account", [&serverGameController, &serverDB, &menuManager, &accountMenuItem, &gameMenu, &friendMenu, &chatMenu, &leaderboardMenu](){
			serverDB.connect("127.0.0.1", DB_SERVER_PORT);
			std::pair<std::string, std::string> usernameAndPassword = menuManager.accountForm();
            sf::Packet packet;

            packet << "Get Account" << usernameAndPassword.first << usernameAndPassword.second;
            serverDB.send(packet);
            if(serverDB.receive(packet) == sf::Socket::Done){
                statusInternetCode statusCode;
                packet >> statusCode;
                if (statusCode == statusInternetCode::SUCCESS_OK){
					serverGameController.connect("127.0.0.1", GAME_CTRL_PORT);
                    menuManager.addMenu(gameMenu.get());
                    menuManager.addMenu(friendMenu.get());
                    menuManager.addMenu(chatMenu.get());
                    menuManager.addMenu(leaderboardMenu.get());
                }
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
	while (true) {
		menuManager.displayMenuNames();
		menuManager.handleNavigation(ch);

		wrefresh(stdscr);
		if ((ch = wgetch(stdscr)) == ERR) {
			nodelay(stdscr, FALSE);
		}
	}
}
