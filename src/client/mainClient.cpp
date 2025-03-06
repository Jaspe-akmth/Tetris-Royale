#include <string.h>
#include "ncurses.h"
#include <locale.h>
#include "ncursesw/cursesw.h"
#include <memory>  // For std::unique_ptr
#include<SFML/Network.hpp>
#include <typeinfo>

#include "../include/endlessGame.hpp"
#include "../include/menuManager.hpp"
#include "../include/displayer.hpp"
#include "../include/chatManager.hpp"


void closeProgram()
{
    endwin();
    exit(0);
}

void initNcurses()
{
    setlocale(LC_ALL, "");
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, true);
    refresh();
}

void game(sf::TcpSocket& server, WINDOW* playersWin, Displayer& displayer, std::vector<Grid>& grid, int& score,
          int& combo)
{
    while (true)
    {
        //TODO Need to handle receiveing
        sf::Packet packet;
        sf::Socket::Status status = server.receive(packet);
        if (status == sf::Socket::Done)
        {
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
        }
        else if (status == sf::Socket::Disconnected)
        {
            // Gérer la déconnexion
            break;
        }
        else
        {
            // Gérer les autres erreurs
            break;
        }
    }
}

bool checkUser(sf::TcpSocket& server, const std::string& friendUsername, const std::string& currentUsername)
{
    sf::Packet checkPacket;
    checkPacket << "Check User" << friendUsername << currentUsername; // Include the command!
    server.send(checkPacket);
    int statusCode;

    if (sf::Packet responsePacket; server.receive(responsePacket) == sf::Socket::Done)
    {
        responsePacket >> statusCode;
    }
    return statusCode == 200;
}

int main()
{
    //DatabaseManager db("database_name"); //voir
    //AccountManager accountManager(db); // Assume AccountManager handles logged-in user info
    // User* currentUser = nullptr; // Pointer to store the current user
    initNcurses();
    sf::TcpSocket server;
    std::string currentUsername;

    MenuManager menuManager(stdscr);
    Logger::reset();
    std::vector<std::pair<std::string, std::function<void()>>> gameMenuItem = {
        {
            "Create Game", [&]()
            {
                int nbPlayer = menuManager.getNumberPlayer();
                std::string typeGame = menuManager.getTypeGame();
                sf::Packet packet;
                packet << "New Game" << std::to_string(nbPlayer) << typeGame;
                server.send(packet);
                while (wgetch(stdscr) != '\n')
                {
                    packet.clear();
                    packet << "Get Matchmaking";
                    server.send(packet);
                    packet.clear();
                    if (server.receive(packet) == sf::Socket::Done)
                    {
                        std::vector<std::string> data;
                        while (!packet.endOfPacket())
                        {
                            std::string temp;
                            packet >> temp;
                            data.push_back(temp);
                        }
                        menuManager.matchmaking(data);
                    }
                }
            }
        },
        {
            "Join Game (TBA)", []()
            {
            }
        },
        {"Exit", []() { closeProgram(); }}
    }; //TODO add the matchmaking screen
    auto gameMenu = std::make_unique<Menu>("Games", gameMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> friendMenuItem = {
        {
            "Add friend", [&currentUsername, &menuManager, &server]()
            {
                if (const std::string friendUsername = menuManager.manageFriendsForm(); checkUser(server, friendUsername, currentUsername))
                    {
                        sf::Packet friendPacket;
                        friendPacket << "New Friend" << currentUsername << friendUsername;
                        server.send(friendPacket);
                    } else
                    {
                        menuManager.displayError("User does not exist!");
                    }
            }
        },
        {
            "Delete friend", [&currentUsername, &menuManager, &server]()
            {
                if (const std::string friendUsername = menuManager.manageFriendsForm(); checkUser(server, friendUsername, currentUsername))
                    {
                        sf::Packet friendPacket;
                        friendPacket << "Del Friend" << currentUsername << friendUsername;
                        server.send(friendPacket);
                    } else
                    {
                        menuManager.displayError("User does not exist!");
                    }
            }
        },
        {
            "Friends list", [&currentUsername, &server, &menuManager]()
            {
                sf::Packet packet;
                packet << "Get Friends" << currentUsername;
                server.send(packet);

                if (sf::Packet responsePacket; server.receive(responsePacket) == sf::Socket::Done)
                {
                    std::vector<std::string> friendsList;
                    std::string friendName;
                    while (responsePacket >> friendName)
                    {
                        friendsList.push_back(friendName);
                    }

                    menuManager.displayFriendsList(friendsList);
                }
                else
                {
                    menuManager.displayError("Failed to retrieve friends list.");
                }
            }
        },

        {"Exit", []() { closeProgram(); }}
    };
    auto friendMenu = std::make_unique<Menu>("Friend", friendMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> chatMenuItem = {
        {
            "Chat", [/*&db,*/ /*&currentUser,*/ &server]()
            {
                sf::Packet packet;
                packet << "Get Chat";
                server.send(packet);
            }
        },
        {"Exit", []() { closeProgram(); }}
    };
    auto chatMenu = std::make_unique<Menu>("Chat", chatMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> leaderboardMenuItem = {
        {
            "Leaderboard", [/*&db,*/ &server]()
            {
                sf::Packet packet;
                packet << "Get LB";
                server.send(packet);
            }
        },
        {"Exit", []() { closeProgram(); }}
    };
    auto leaderboardMenu = std::make_unique<Menu>("Leaderboard", leaderboardMenuItem, stdscr);

    std::vector<std::pair<std::string, std::function<void()>>> accountMenuItem = {
        {
            "Create account", [&menuManager, &server]()
            {
                std::pair<std::string, std::string> usernameAndPassword = menuManager.accountForm();
                sf::Packet packet;
                server.connect("127.0.0.1", 5000);
                packet << "New Account" << usernameAndPassword.first << usernameAndPassword.second;
                server.send(packet);
                server.disconnect();
            }
        },
        {
            "Login account",
            [&server, &menuManager, &gameMenu, &friendMenu, &chatMenu, &leaderboardMenu, &currentUsername]()
            {
                server.connect("127.0.0.1", 5000);
                std::pair<std::string, std::string> usernameAndPassword = menuManager.accountForm();
                currentUsername = usernameAndPassword.first;
                sf::Packet packet;

                packet << "Get Account" << usernameAndPassword.first << usernameAndPassword.second;
                server.send(packet);
                if (server.receive(packet) == sf::Socket::Done)
                {
                    int statusCode;
                    packet >> statusCode;
                    if (statusCode == 200)
                    {
                        menuManager.addMenu(gameMenu.get());
                        menuManager.addMenu(friendMenu.get());
                        menuManager.addMenu(chatMenu.get());
                        menuManager.addMenu(leaderboardMenu.get());
                    }
                    else
                    {
                        server.disconnect();
                    }
                }
            }
        },
        {"Exit", []() { closeProgram(); }}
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
}
