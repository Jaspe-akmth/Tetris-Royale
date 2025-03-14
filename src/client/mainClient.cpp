#include <string.h>
#include "ncurses.h"
#include <locale.h>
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

void startGame(sf::TcpSocket& gameServer, Displayer& displayer, int idPlayer, int nbPlayer, bool isPlayer, std::string username, sf::TcpSocket& serverDB) {
    int score = 0;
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
    while((input = wgetch(gameWindow)) != 'e'){
        sf::Packet packet;
        packet.clear();
        packet << "Get Game";
        gameServer.send(packet);
        packet.clear();
        sf::Socket::Status serverStatus = gameServer.receive(packet);
        statusInternetCode requestStatus;
        if (serverStatus == sf::Socket::Done) {
            packet >>requestStatus;
            if (requestStatus == statusInternetCode::SUCCESS_OK){
                std::vector<Grid> grids;
                std::vector<int> combos, scores; //TODO Retrieve combo && score in data
                packet >> grids >> combos >> scores;
                score = scores[0];
                displayer.displayGame(grids, scores, combos);
                packet.clear();
            }
        }
        if(isPlayer){
            packet << "Give input" << input;
            gameServer.send(packet);
            gameServer.receive(packet);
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

void matchmaking(sf::TcpSocket& gameServer, std::string username, Displayer& displayer, sf::TcpSocket& serverDB){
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
        startGame(gameServer, displayer, idPlayer, players.size(), true,  username, serverDB);
    }
    else{
        startGame(gameServer, displayer, -1, players.size(), false, username, serverDB);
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
                                        matchmaking(gameServer, currentUsername, displayer, serverDB);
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
                                    matchmaking(gameServer, currentUsername, displayer, serverDB);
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
                                              menuManager.displayMessage("Successfully added " + friendUsername + "!");

                                          } else {
                                              if (status == statusInternetCode::BAD_REQUEST){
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
                                          statusInternetCode status;
                                          friendPacket >> status;
                                          if(status == statusInternetCode::SUCCESS_OK){
                                              menuManager.displayMessage("Successfully deleted " + friendUsername + "!");
                                          } else {
                                              if (status == statusInternetCode::BAD_REQUEST){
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
            {"Chat", [&currentUsername, &serverDB, &menuManager] () {
                // Reception des messages
                sf::Packet packet;
                packet << "Get Chat";  // Envoi de la requête pour récupérer les messages
                serverDB.send(packet);

                sf::Packet responsePacket;

                int attempts = 3;
                while (attempts-- > 0) {
                    if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
                        //std::cout << "[Client] Data received. Packet size: " << responsePacket.getDataSize() << std::endl;
                        break;
                    }
                }

                std::vector<std::pair<std::string, std::string>> chatMessages;
                std::string sender, message;

                while (responsePacket >> sender >> message) {
                    chatMessages.push_back({sender, message}); // Ajoute chaque message à la liste
                    //std::cout << "[Client] Received message: " << sender << ": " << message << std::endl;

                }

                //std::cout << "std::cout << \"[Client] Total messages received: \" << chatMessages.size() << std::endl; Messages received: " << chatMessages.size() << std::endl;


                std::string chatDisplay;
                if (!chatMessages.empty()) {
                    for (const auto& msg : chatMessages) {
                        chatDisplay += msg.first + ": " + msg.second + "\n";  // Formater les messages
                    }
                } else {
                    chatDisplay = "No new messages.";
                }
                //std::cout << chatDisplay << endl;

                // Affichage dans une boîte de dialogue

                menuManager.displayMessage(chatDisplay);

            }},

            {"Send Message", [&currentUsername, &serverDB, &menuManager] () {
                std::string sender = currentUsername;  // Exemple: Nom de l'utilisateur
                // Envoi du message au serveur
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

                // Affichage de la confirmation de l'envoi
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
}

