#pragma once
#include "menu.h"
#include <vector>
#include <string>

class Menu {
public:
    MENU* menu;
    std::vector<ITEM*> items;
    std::string name;
    WINDOW* window;
    WINDOW* subwindow;

    // Constructor to initialize the menu with items and window
    Menu(const std::string& name, const std::vector<std::string>& menuItems, WINDOW* win);

    // Destructor to clean up allocated memory
    ~Menu();

    // Display the menu name at the top
    void displayMenuName(int start_x, bool highlight);
};