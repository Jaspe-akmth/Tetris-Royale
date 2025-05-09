#include <string.h>
#include <ncurses.h>
#include <locale.h>
#include <iostream>
#include <unistd.h>
#include "ncursesw/cursesw.h"
#include <memory>  // For std::unique_ptr
#include <SFML/Network.hpp>
#include <atomic>
#include <chrono>
#include <thread>
#include "../include/endlessGame.hpp"
#include "../include/menuManager.hpp"
#include "../include/displayer.hpp"
#include "../include/serverConst.hpp"
#include "../include/gameConst.hpp"
#include "../include/chatManager.hpp"

template <typename T>
void addLogs(const T& data, const char end='\n'){
//	Logger::add("Client", std::chrono::system_clock::now(), ' ');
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

    int targetId = 0; //Shouldn't exists but ...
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
    bool isFlashed = false;
    while((input = wgetch(gameWindow)) != 'e')
    {
        sf::Packet packet;
        packet.clear();
        packet << "Get Game";
        gameServer.send(packet);
        packet.clear();
        //Réception Données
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
                                          //Gerer le traitement de donnee
                displayer.displayGame(grids, scores, combos, targetId, isFlashed);
                packet.clear();
            }
        }
        //Envoi Données
        if(isPlayer)
        {
            packet.clear();
            packet << "Give input" << input;
            gameServer.send(packet);
            if (gameServer.receive(packet) == sf::Socket::Done)
            {
                packet >> requestStatus;
                if (requestStatus == StatusInternetCode::END_OF_GAME)
                {
                    gameServer.disconnect();
                    return;
                }
            }
            packet.clear();
            if(typeGame == TypeGameId::Royal)
            {
                packet << "Execute Power";
                if(input == 'n')
                {
                    targetId++;
                    targetId %= nbPlayer;
                    packet << idPlayer << 5000;
                }
                else if(input == 'p')
                {
                    targetId--;
                    targetId %= nbPlayer;
                    packet << idPlayer << 5000;
                }
                else if(input == '1')
                {
                    packet << targetId << Power::INVERT_CTRL;
                }
                else if(input == '2')
                {
                    packet << targetId << Power::BLOCK_CTRL;
                }
                else if(input == '3')
                {
                    packet << targetId << Power::INCR_SPEED;
                }
                else if(input == '4')
                {
                    packet << targetId << Power::LIGHTNING;
                }
                else if(input == '5')
                {
                    packet << targetId << Power::FLASH;
                }
                //BONUS
                else if(input == '6')
                {
                    packet << idPlayer << Power::TRANSFORM_PIECES;
                }
                else if(input == '7')
                {
                    packet << idPlayer << Power::DECR_SPEED;
                }
                else
                {
                    packet << idPlayer << 5000;
                }

                gameServer.send(packet);
                packet.clear();

                gameServer.receive(packet);
                packet >> requestStatus;
                packet >> isFlashed;
                packet.clear();
            }
            else if(typeGame == TypeGameId::Classic)
            {
                packet.clear();
                packet << "Execute Power" << idPlayer << Power::ADD_ROW;
                gameServer.send(packet);
                packet.clear();
                gameServer.receive(packet);

            }
        }
        packet.clear();
    }
    if (nbPlayer == 1)
    {
        sf::Packet updatePacket;
        updatePacket << "Update score for LB" << username << score;
        serverDB.send(updatePacket);
        usleep(100 * 1000);
    }

    clear();
    refresh();
    delwin(gameWindow);
}

void matchmaking(sf::TcpSocket& gameServer, sf::TcpSocket& serverDB, std::string username, Displayer& displayer, int gamePort)
{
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
    if (gameServer.receive(packet) != sf::Socket::Done)
    {
        return;
    }
    packet >> statusCode;
    if(statusCode != StatusInternetCode::SUCCESS_OK)
        return;
    packet >> typeUser >> typeGame;

    clear();
    refresh();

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
            displayer.displayMatchmaking(players, observers, gamePort);
        }
    }while((input = wgetch(matchmakingWindow)));

    int idPlayer;
    packet >> idPlayer;

    clear();
    refresh();
    delwin(matchmakingWindow);

    if(typeUser == "Player")
    {
        startGame(gameServer, serverDB, displayer, idPlayer, players.size(), true, typeGame, username);
    }
    else
    {
        startGame(gameServer, serverDB, displayer, -1, players.size(), false, typeGame, username);
    }
}

void displayMiniChat(WINDOW* chatWin, const std::vector<std::pair<std::string, std::string>>& chatHistory) {
    werase(chatWin);

    // Display the last few messages (limit to the height of the chat window)
    int y, x;
    getmaxyx(chatWin, y, x);
    int startLine = std::max(0, static_cast<int>(chatHistory.size()) - y + 1);
    for (int i = startLine; i < chatHistory.size(); ++i)
    {
        const auto& [username, message] = chatHistory[i];
        mvwprintw(chatWin, i - startLine, 0, "%s: %s", username.c_str(), message.c_str());
    }

    wrefresh(chatWin);  // Refresh the window to display updates
}

int main(int argc, const char* argv[]){
    Logger::reset("Client");
    initNcurses();

    bool colorless;
    for (int i = 1; i < argc; ++i)// Start at 1 since argv[0] is the program name
    { 
        std::string arg = argv[i];
        if (arg == "--colorless")
        {
            colorless = true;
        }
    }

    sf::TcpSocket serverDB, serverGameController, gameServer;
    Displayer displayer(colorless);
    std::string currentUsername;
    MenuManager menuManager(stdscr);
    std::vector<std::thread> threadsVector;

    //Chat things
    std::vector<std::pair<std::string, std::string>> chatHistory;
    std::atomic<bool> running(true);
    //Defining Menu && menut item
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
                if (serverGameController.receive(packet) == sf::Socket::Done)
                {
                    StatusInternetCode statusCode;
                    packet >> statusCode;
                    if (statusCode == StatusInternetCode::NOT_FOUND)
                    {
                        return;
                    }
                    else if(statusCode == StatusInternetCode::SUCCESS_OK)
                    {
                        int gamePort, idPlayer;
                        packet >> gamePort >> idPlayer;

                        sf::Socket::Status status;
                        while((status = gameServer.connect("127.0.0.1", gamePort)) != sf::Socket::Done); //Tries to connect to GameServ in a loop

                        running = false; //TODO should be stopped when the game is launch not at matchmaking
                        matchmaking(gameServer, serverDB, currentUsername, displayer, gamePort);
                        curs_set(1);
                    }
                }
            }},
        {"Join Game (TBA)", [&]()
            {
                sf::Packet packet;
                Displayer displayer(true);
                int gamePort;
                displayer.displayPageOfRequestPort(gamePort);
                packet << "Join Game" << gamePort;
                serverGameController.send(packet);

                packet.clear();

                StatusInternetCode statusCode;
                if (serverGameController.receive(packet) != sf::Socket::Done)
                {
                    return;
                }
                packet >> statusCode;
                if(statusCode == StatusInternetCode::SUCCESS_OK)
                {
                    packet >> gamePort;
                    gameServer.connect("127.0.0.1", gamePort);
                    running = false; //TODO should be stopped when the game is launch not at matchmaking
                    matchmaking(gameServer, serverDB, currentUsername, displayer, gamePort);
                }
            }},
        {"Exit", [](){closeProgram();}}
    }; //TODO add the matchmaking screen
    auto gameMenu = std::make_unique<Menu>("Games", gameMenuItem, stdscr);



    std::vector<std::pair<std::string, std::function<void()>>> friendMenuItem = {
        {"Add friend", [&currentUsername, &menuManager, &serverDB]()
            {
                const std::string friendUsername = menuManager.manageFriendsForm();
                sf::Packet friendPacket;
                friendPacket << "New Friend" << currentUsername << friendUsername;
                serverDB.send(friendPacket);
                friendPacket.clear();
                if(serverDB.receive(friendPacket) == sf::Socket::Done)
                {
                    StatusInternetCode status;
                    friendPacket >> status;
                    if(status == StatusInternetCode::SUCCESS_OK)
                    {
                        menuManager.displayMessage("Successfully added " + friendUsername + "!");

                    }else 
                    {
                        if (status == StatusInternetCode::BAD_REQUEST)
                        {
                            menuManager.displayMessage("Username already added in friends list !");
                        }else 
                        {
                            menuManager.displayMessage("Username does not exist!");
                        }
                    }
                }
            }
        },
        {"Delete friend", [&currentUsername, &menuManager, &serverDB]()
            {
                const std::string friendUsername = menuManager.manageFriendsForm();
                sf::Packet friendPacket;
                friendPacket << "Del Friend" << currentUsername << friendUsername;
                serverDB.send(friendPacket);
                friendPacket.clear();

                if(serverDB.receive(friendPacket) == sf::Socket::Done)
                {
                    StatusInternetCode status;
                    friendPacket >> status;
                    if(status == StatusInternetCode::SUCCESS_OK)
                    {
                        menuManager.displayMessage("Successfully deleted " + friendUsername + "!");
                    }else
                    {
                        if (status == StatusInternetCode::BAD_REQUEST)
                        {
                            menuManager.displayMessage("Username not found in friends list !");
                        }else 
                        {
                            menuManager.displayMessage("Username does not exist!");
                        }
                    }
                }
            }
        },
        {"Friends list", [&currentUsername, &serverDB, &menuManager]()
            {
                isChatBlocked.store(true);
                std::vector<std::string> friendsList;
				sf::Packet packet;
    			packet << "Get Friends" << currentUsername;
    			serverDB.send(packet);

    			sf::Packet responsePacket;

    			int attempts = 5;
    			bool receivedData = false;

    			while (attempts-- > 0) {
       				if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
            			std::string responseType;
            			responsePacket >> responseType;
            			if (responseType == "FRIENDS") {
                			responsePacket >> friendsList;
                			receivedData = true;
                			break;
            			}
        			}
        			std::this_thread::sleep_for(std::chrono::milliseconds(200));
    			}

                menuManager.displayFriendsList(friendsList); //should be in displayer

            }
        },
        {"Exit", [](){closeProgram();}}
    };
    auto friendMenu = std::make_unique<Menu>("Friend", friendMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> chatMenuItem = {
        {"Send Chat", [&menuManager, &serverDB, &currentUsername]()
            {
                std::atomic<bool> running(true);
                // Start the chat UI
                std::string message;
                while (running) 
                {
                    message = menuManager.manageChat();

                    if (!message.empty())
                    {
                        sf::Packet sendPacket;
                        sendPacket << "Send Chat" << message << currentUsername;
                        serverDB.send(sendPacket);  // Send the message to the server
                    }else
                    {
                        running = false;  // Stop the chat loop if no message is entered
                    }
                }
            }},
        {"Exit", [](){closeProgram();}}
    };
    auto chatMenu = std::make_unique<Menu>("Chat", chatMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> leaderboardMenuItem = {
        {"Leaderboard", [&serverDB, &menuManager]()
            {
				isChatBlocked.store(true);
                std::vector<std::pair<std::string, int>> leaderboard;
                sf::Packet packet;
				packet << "Get LB";
                serverDB.send(packet);
                sf::Packet responsePacket;

                int attempts = 5;
                bool receivedData = false;

                while (attempts-- > 0) {
                	if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
                    	std::string responseType;
                        responsePacket >> responseType;

                        if (responseType == "LB") {
                        	sf::Uint32 count;
                            responsePacket >> count;

                            for (sf::Uint32 i = 0; i < count; ++i) {
                            	std::string username;
                                int score;

                                if (!(responsePacket >> username >> score)) {
                                	break;
                                }
                                leaderboard.emplace_back(username, score);
                            }
                            receivedData = true;
                            break;
                        }
                    }
                    std::this_thread::sleep_for(std::chrono::milliseconds(200));
                }

                menuManager.displayLeaderboard(leaderboard);
            }
        },
        {"Exit", [](){closeProgram();}}
    };

    auto leaderboardMenu = std::make_unique<Menu>("Leaderboard", leaderboardMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> accountMenuItem = {
        {"Create account", [&menuManager, &serverDB]()
            {
                clear();
                refresh();
                std::pair<std::string, std::string> usernameAndPassword = menuManager.accountForm();

                sf::Packet packet;
                serverDB.connect("127.0.0.1", DB_SERVER_PORT);
                packet <<"New Account"<< usernameAndPassword.first << usernameAndPassword.second;
                serverDB.send(packet);
                packet.clear();

                if (serverDB.receive(packet) == sf::Socket::Done) {
                    StatusInternetCode status;
                    packet >> status;
                        if (status == StatusInternetCode::SUCCESS_OK) {
                            menuManager.displayMessage("Compte créé avec succès.");
                        } else if (status == StatusInternetCode::BAD_REQUEST) {
                              menuManager.displayMessage("Le nom d'utilisateur est déjà utilisé.");
                          }
                }

                serverDB.disconnect();
            }},
        {"Login account", [&]()
            {
                clear();
                refresh();
                serverDB.connect("127.0.0.1", DB_SERVER_PORT);
                std::pair<std::string, std::string> usernameAndPassword = menuManager.accountForm();
                sf::Packet packet;

                packet << "Get Account" << usernameAndPassword.first << usernameAndPassword.second;

                serverDB.send(packet);
                packet.clear();
                if(serverDB.receive(packet) == sf::Socket::Done)
                {
                    StatusInternetCode statusCode;
                    packet >> statusCode;
                    if (statusCode == StatusInternetCode::SUCCESS_OK)
                    {
                        serverGameController.connect("127.0.0.1", GAME_CTRL_PORT);
                        currentUsername = usernameAndPassword.first;
                        menuManager.addMenu(gameMenu.get());
                        menuManager.addMenu(friendMenu.get());
                        menuManager.addMenu(chatMenu.get());
                        menuManager.addMenu(leaderboardMenu.get());
                        
                        displayer.initWindowChat();
                        //Launching chat Threads
                        std::thread fetchMessages([&]()
                            {
                                ChatManager::fetchMessages(serverDB, running, chatHistory);
                            });
                        std::thread updateChatWindow([&]() 
                            {
                                while (running) 
                                {
                                displayMiniChat(displayer.getChatWindow(), chatHistory);
                                std::this_thread::sleep_for(std::chrono::milliseconds(250));  // Refresh UI every 250ms
                                }
                            });
                        threadsVector.emplace_back(std::move(fetchMessages)); // Move because apparently emplace_back use the copy constructor
                        threadsVector.emplace_back(std::move(updateChatWindow)); // Same
                    }
                    //Maybe add something in case server is not running
                    else
                    {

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
    while (true)
    {
        menuManager.displayMenuNames();
        menuManager.handleNavigation(ch);


        wrefresh(stdscr);
        if ((ch = wgetch(stdscr)) == ERR)
        {
            nodelay(stdscr, FALSE);
        }
    }

    running = false;
    for(std::thread& thread:threadsVector)
        thread.join();
}
