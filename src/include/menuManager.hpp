#pragma once
#include "menu.hpp"
#include <form.h>
#include <thread>
#include <SFML/Network.hpp>  // Inclure l'en-tête de SFML pour les sockets réseau
#include <cstring>
#include <sstream>
#include <typeinfo>
#include <chrono>
#include <mutex>
#include "endlessGame.hpp"
#include "displayer.hpp"
#include "serverConst.hpp"
#include "globalState.hpp"
#include <iostream>
#include <ncurses.h>
#include <string>

class MenuManager {
private:
    std::vector<std::string> chatMessages;  // Contient les messages reçus
    std::mutex chatMutex;                   // Mutex pour accéder aux messages de manière sûre entre threads
    bool chatThreadRunning = true;
    std::thread chatThread;

    std::vector<Menu*> menus;
    size_t current_menu_index = 0;
    WINDOW* menuWindow;
    WINDOW* persistentMessageWin = nullptr; // Stocke la fenêtre de message


public:
    MenuManager(WINDOW* win);
    ~MenuManager();


    void addMenu(Menu* menu);
    void initializeMenus();
    void displayMenuNames();
    void switchMenu(int number);
    void handleNavigation(int ch);
    std::pair<std::string, std::string> accountForm();
    std::string manageFriendsForm();
    void displayFriendsList(std::vector<std::string>);
    std::string manageChat();
    const std::vector<Menu*>& getMenus() const;
	int getNumberPlayer();
	std::string getTypeGame();
    void displayMessage(std::string);
    void displayLeaderboard(const std::vector<std::pair<std::string, int>>& leaderboard);
};
