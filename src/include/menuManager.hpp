#pragma once

#include "menu.hpp"
#include <form.h>

class MenuManager {
private:
    std::vector<Menu*> menus;
    size_t current_menu_index = 0;
    WINDOW* menuWindow;
    Menu* temporaryMenu = nullptr; // Pointer to a temporary menu

public:
    MenuManager(WINDOW* win);
    ~MenuManager();

    void addMenu(Menu* menu);
    void initializeMenus();
    void displayMenuNames();
    void switchMenu(int number);
    void handleNavigation(int ch);
    void addTemporaryMenu(Menu* menu);  // Adds a temporary menu
    void removeTemporaryMenu();        // Removes the temporary menu
    std::pair<std::string, std::string> accountForm();
    std::string manageFriendsForm();
    void displayFriendsList(std::vector<std::string>);
    //void matchmaking(std::vector<std::string> usernames);
    const std::vector<Menu*>& getMenus() const;
	int getNumberPlayer();
	std::string getTypeGame();
    void displayMessage(std::string);
    void displayLeaderboard(const std::vector<std::pair<std::string, int>>& leaderboard);
};
