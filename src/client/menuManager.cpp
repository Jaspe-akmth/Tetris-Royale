#include "menuManager.hpp"

MenuManager::MenuManager(WINDOW* win) : menuWindow(win) {}

void MenuManager::addMenu(Menu* menu) {
    menus.push_back(menu);
}

void MenuManager::initializeMenus() {
    if (menus.empty()) return;

    post_menu(menus[0]->menu);

    wrefresh(menus[0]->subwindow);
    wrefresh(menuWindow);
}

void MenuManager::displayMenuNames() {
    int x = 2;
    for (size_t i = 0; i < menus.size(); ++i) {
        bool highlight = (i == current_menu_index);
        menus[i]->displayMenuName(x, highlight);
        
        x += 30;
    }
    wrefresh(menuWindow);
}

void MenuManager::switchMenu(int number){
    unpost_menu(menus[current_menu_index]->menu);
    wclear(menus[current_menu_index]->subwindow);
    wrefresh(menus[current_menu_index]->subwindow);

    current_menu_index = (current_menu_index + number) % menus.size();

    post_menu(menus[current_menu_index]->menu);
    wrefresh(menus[current_menu_index]->subwindow);
}

void MenuManager::handleNavigation(int ch) {
    switch (ch) {
        case KEY_RIGHT:
            switchMenu(1);
            break;
        case KEY_LEFT:
            switchMenu(-1);
            break;
        case KEY_DOWN:
            menu_driver(menus[current_menu_index]->menu, REQ_DOWN_ITEM);
            break;
        case KEY_UP:
            menu_driver(menus[current_menu_index]->menu, REQ_UP_ITEM);
            break;
        case '\n':
            menus[current_menu_index]->executeCallback();
            break;
        case ERR:
            switchMenu(0);
            break;
        }
    wrefresh(menuWindow);
    displayMenuNames();
}

const std::vector<Menu*>& MenuManager::getMenus() const {
    return menus;
}

// int MenuManager::getCurrentMenuIndex() const {
//     return current_menu_index;
// }

MenuManager::~MenuManager(){
    for (auto& menu : getMenus())
        delete menu;
}
