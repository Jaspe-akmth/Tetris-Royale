#include "../include/menu.hpp"

Menu::Menu(const std::string& name, const std::vector<std::pair<std::string, std::function<void()>>>& menuItems, WINDOW* win) : name(name), window(win){
    // Create items for the menu
    for (const auto& [label, callback] : menuItems) {
        ITEM* item = new_item(label.c_str(), "");
        items.push_back(item);
        set_item_userptr(item, new std::function<void()>(callback));
    }
    items.push_back(nullptr); // Null-terminate item list

    // Create the menu
	Logger::add("L'erreur est ici après");
	Logger::add(items.data());
	Logger::add(items.size());
    menu = new_menu(items.data());
	Logger::add("L'erreur est ici avant");
    set_menu_win(menu, window);
    subwindow = derwin(window, LINES - 4, COLS / 2, 2, 2);
    set_menu_sub(menu, subwindow);
}

Menu::~Menu() {
    for (auto& item : items) {
        delete (std::function<void()>*)item_userptr(item);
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

void Menu::executeCallback() {
        ITEM* currentItem = current_item(menu);
        if (currentItem) {
            std::function<void()>* callback = (std::function<void()>*)item_userptr(currentItem);
            if (callback) {
                (*callback)(); // Execute the linked function
            }
        }
    }
