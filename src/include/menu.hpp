#pragma once

#include <vector>
#include <string>
#include <functional>

#include "menu.h"
#include "logger.hpp"

/**
 * @class Menu
 * @brief Represents a menu in the application.
 * 
 * This class provides functionality for creating and managing menus, including displaying menu names
 * and executing associated callbacks.
 */
class Menu {
    public:
        MENU* menu; /**< Pointer to the ncurses menu object. */
        std::vector<ITEM*> items; /**< A vector of menu items. */
        std::vector<ITEM*> itemMatchmaking; /**< A vector of items specific to matchmaking. */
        std::string name; /**< The name of the menu. */
        WINDOW* window; /**< Pointer to the ncurses window for the menu. */
        WINDOW* subwindow; /**< Pointer to the ncurses subwindow for the menu. */

        /**
         * @brief Constructs a Menu object.
         * 
         * @param name The name of the menu.
         * @param menuItems A vector of pairs containing menu item names and their associated callbacks.
         * @param win Pointer to the ncurses window for the menu.
         */
        Menu(const std::string& name, const std::vector<std::pair<std::string, std::function<void()>>>& menuItems, WINDOW* win);

        /**
         * @brief Destructor for the Menu class.
         */
        ~Menu();

        /**
         * @brief Displays the menu name on the screen.
         * 
         * @param start_x The starting x-coordinate for displaying the menu name.
         * @param highlight Indicates whether the menu name should be highlighted.
         */
        void displayMenuName(int start_x, bool highlight);

        /**
         * @brief Executes the callback associated with the currently selected menu item.
         */
        void executeCallback();
};