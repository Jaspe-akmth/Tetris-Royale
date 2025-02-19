#pragma once

#include "menu.hpp"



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



    const std::vector<Menu*>& getMenus() const;
        // int getCurrentMenuIndex() const;
};