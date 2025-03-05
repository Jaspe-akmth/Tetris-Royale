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

void game(sf::TcpSocket& server, WINDOW* playersWin, Displayer& displayer, std::vector<Grid> grids, int index) {
	while(wgetch(stdscr) != 'e'){//TODO Need to handle receiveing
		sf::Packet packet;
        sf::Socket::Status status = server.receive(packet);
		if (status == sf::Socket::Done) {
            // recevoir les donné
            std::string data;
            packet >> data;
            // gerer le traitement de donnee
            displayer.display(grid, score, combo);
            
            int input;
            wscanw(playersWin, "%d", &input);
            sf::Packet sendPacket;
            sendPacket << input;
            server.send(sendPacket);
        } else if (status == sf::Socket::Disconnected) {
            // Gérer la déconnexion
            break;
        } else {
            // Gérer les autres erreurs
            break;
        }
	}
}

int main(){
	//DatabaseManager db("database_name"); //voir 
	//AccountManager accountManager(db); // Assume AccountManager handles logged-in user info
	// User* currentUser = nullptr; // Pointer to store the current user
	initNcurses();
	sf::TcpSocket server;

	MenuManager menuManager(stdscr);
	Logger::reset();
	std::vector<std::pair<std::string, std::function<void()>>> gameMenuItem = {
		{"Create Game", [&](){
            std::string typeGame = menuManager.getTypeGame();
            int nbPlayer = 1;
            if (typeGame != "Endless" && typeGame != "Duel"){
                nbPlayer = menuManager.getNumberPlayer();
            }
            else if(typeGame == "Duel"){
                nbPlayer = 2;
            }
			sf::Packet packet;
            packet << "New Game";
            server.send(packet);
            packet.clear();
            int statusCode;
            if (server.receive(packet) != sf::Socket::Done){
                packet >> statusCode;
                if (statusCode == 404){
                    std::cout << "No game available" << std::endl;
                    return;
                }
            }
            std::vector<std::string> data;
            while(wgetch(stdscr) != '\n' && typeGame != "Endless"){
                packet.clear();
                packet << "Get Matchmaking";
                server.send(packet);
                packet.clear();
                if (server.receive(packet) == sf::Socket::Done){
                    while(!packet.endOfPacket()){
                        std::string temp;
                        packet >> temp;
                        data.push_back(temp);
                    }
                    menuManager.matchmaking(data);   
                }
            }
            Displayer displayer = Displayer(false, nbPlayer);
            packet.clear();
            packet << "get Grids";
            server.send(packet);
            packet >> statusCode;
            std::string request;
            packet >> request;
            if (server.receive(packet) == sf::Socket::Done){
                std::vector<Grid> grids;
                while (!packet.endOfPacket()){
                    Grid temp;
                    packet >> temp;
                    grids.push_back(temp);   
                }
                game(server, stdscr, displayer, grids, 0);
			}
		},
		{"Join Game (TBA)", [&](){ 
            sf::Packet packet;
            packet << "Join Game";
            server.send(packet);
            packet.clear();
            int statusCode;
            if (server.receive(packet) != sf::Socket::Done){
                packet >> statusCode;
                if (statusCode == 404){
                    std::cout << "No game available" << std::endl;
                    return;
                }
            }
            packet.clear();
            while(true){
                packet.clear();
                packet << "Get Matchmaking";
                server.send(packet);
                packet.clear();
                if (server.receive(packet) == sf::Socket::Done){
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
            game(server, stdscr, displayer, grids, 0);
        }
        },
		{"Exit", [](){closeProgram();}}
    }
    }; //TODO add the matchmaking screen
	auto gameMenu = std::make_unique<Menu>("Games", gameMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> friendMenuItem = {
		{"Add friend", [/*&currentUser,*/ &server](){
            sf::Packet packet;
            packet << "New Friend";
            server.send(packet);
        }},
        {"Delete friend", [/*&currentUser,*/ &server](){
            sf::Packet packet;
            packet << "Del Friend";
            server.send(packet);
        }},
        {"Friends list", [/*&currentUser,*/ &server](){
            sf::Packet packet;
            packet << "List Friend";
            server.send(packet);
        }},
        {"Exit", [](){closeProgram();}}
	};
	auto friendMenu = std::make_unique<Menu>("Friend", friendMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> chatMenuItem = {
		{"Chat", [/*&db,*/ /*&currentUser,*/ &server](){
            sf::Packet packet;
            packet << "Get Chat";
            server.send(packet);
        }},
        {"Exit", [](){closeProgram();}}
	};
	auto chatMenu = std::make_unique<Menu>("Chat", chatMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> leaderboardMenuItem = {
		{"Leaderboard", [/*&db,*/ &server](){
            sf::Packet packet;
            packet << "Get LB";
            server.send(packet);
        }},
        {"Exit", [](){closeProgram();}}
	};
	auto leaderboardMenu = std::make_unique<Menu>("Leaderboard", leaderboardMenuItem, stdscr);

	std::vector<std::pair<std::string, std::function<void()>>> accountMenuItem = {
		{"Create account", [&menuManager, &server](){
            std::pair<std::string, std::string> usernameAndPassword = menuManager.accountForm();
            sf::Packet packet;
            server.connect("127.0.0.1", 5000);
            packet <<"New Account"<< usernameAndPassword.first << usernameAndPassword.second;
            server.send(packet);
            server.disconnect();
        }},
		{"Login account", [&server, &menuManager, &accountMenuItem, &gameMenu, &friendMenu, &chatMenu, &leaderboardMenu](){
            server.connect("127.0.0.1", 5000);
			std::pair<std::string, std::string> usernameAndPassword = menuManager.accountForm();
            sf::Packet packet;

            packet << "Get Account" << usernameAndPassword.first << usernameAndPassword.second;
            server.send(packet);
            if(server.receive(packet) == sf::Socket::Done){
                int statusCode;
                packet >> statusCode;
                if (statusCode == 200){
                    menuManager.addMenu(gameMenu.get());
                    menuManager.addMenu(friendMenu.get());
                    menuManager.addMenu(chatMenu.get());
                    menuManager.addMenu(leaderboardMenu.get());
                }
                else{
                    server.disconnect();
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
