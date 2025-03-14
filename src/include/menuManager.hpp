#pragma once
#include "menu.hpp"
#include <form.h>
#include <thread>

class MenuManager {
private:
    std::vector<Menu*> menus;
    size_t current_menu_index = 0;
    WINDOW* menuWindow;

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
    void updateChat(const std::vector<std::tuple<std::string, std::string, std::string>>& chatHistory);
    const std::vector<Menu*>& getMenus() const;
	int getNumberPlayer();
	std::string getTypeGame();
    void displayMessage(std::string);
    void displayLeaderboard(const std::vector<std::pair<std::string, int>>& leaderboard);
};
