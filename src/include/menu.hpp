#pragma once

#include <vector>
#include <string>
#include <functional>

#include "menu.h"
#include "logger.hpp"

class Menu {
    public:
        MENU* menu;
        std::vector<ITEM*> items;
        std::vector<ITEM*> itemMatchmaking;
        std::string name;
        WINDOW* window;
        WINDOW* subwindow;

        Menu(const std::string& name, const std::vector<std::pair<std::string, std::function<void()>>>& menuItems, WINDOW* win);
        ~Menu();

        void displayMenuName(int start_x, bool highlight);
        void executeCallback();
};
