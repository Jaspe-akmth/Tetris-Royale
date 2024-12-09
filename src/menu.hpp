#pragma once
#include "menu.h"
#include <vector>
#include <string>
#include <functional>

class Menu {
public:
    MENU* menu;
    std::vector<ITEM*> items;
    std::string name;
    WINDOW* window;
    WINDOW* subwindow;

    Menu(const std::string& name, const std::vector<std::pair<std::string, std::function<void()>>>& menuItems, WINDOW* win);

    ~Menu();

    void displayMenuName(int start_x, bool highlight);

    void executeCallback();
};