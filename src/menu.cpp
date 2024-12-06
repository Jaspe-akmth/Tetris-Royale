#include "menu.hpp"

Menu::Menu(const std::string& name, const std::vector<std::string>& menuItems, WINDOW* win) : name(name), window(win){
    // Create items for the menu
    for (const auto& item : menuItems) {
        items.push_back(new_item(item.c_str(), ""));
    }
    items.push_back(nullptr); // Null-terminate item list

    // Create the menu
    menu = new_menu(items.data());
    set_menu_win(menu, window);
    subwindow = derwin(window, LINES - 4, COLS / 2 - 6, 2, 2);
    set_menu_sub(menu, subwindow);
}

Menu::~Menu() {
    for (auto& item : items) {
        free_item(item);
    }
    free_menu(menu);
}

void Menu::displayMenuName(int start_x, bool highlight = false) {
    if (highlight) {
        wattron(window, A_REVERSE); // Highlight selected menu
    }
    mvwprintw(window, 1, start_x, "%s", name.c_str());
    if (highlight) {
        wattroff(window, A_REVERSE);
    }
}
