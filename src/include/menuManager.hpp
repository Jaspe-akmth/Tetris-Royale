#pragma once
#include "menu.hpp"
#include <form.h>

class MenuManager {
private:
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
    std::string displayChatInput();
    void displayPersistentMessage(const std::string& message);
    void clearPersistentMessage();
    void handleNavigation(int ch);
    std::pair<std::string, std::string> accountForm();
    std::string manageFriendsForm();
    void displayFriendsList(std::vector<std::string>);
    const std::vector<Menu*>& getMenus() const;
	int getNumberPlayer();
	std::string getTypeGame();
    void displayMessage(std::string);
    void displayLeaderboard(const std::vector<std::pair<std::string, int>>& leaderboard);
};
