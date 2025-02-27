#include "../include/menuManager.hpp"

#define spaceBetweenNameMenu 12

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

        x += spaceBetweenNameMenu;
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

int MenuManager::getNumberPlayer(){
	int numberOfPlayers;
	// Window for picking number of players
	WINDOW* playersWin = newwin(10, 40, 5, 5);
	box(playersWin, 0, 0);
	mvwprintw(playersWin, 1, 1, "Pick Number of Players (1-9): ");
	wrefresh(playersWin);

	// Input for number of players
	echo();
	wscanw(playersWin, "%d", &numberOfPlayers);
	noecho();

	// Validate number of players
	if (numberOfPlayers < 1 || numberOfPlayers > 9) {
		mvwprintw(playersWin, 3, 1, "Invalid input. Defaulting to 1 player.");
		numberOfPlayers = 1;
	}
	else {
		mvwprintw(playersWin, 3, 1, "Selected %d player(s).", numberOfPlayers);
	}

	wrefresh(playersWin);
	wgetch(playersWin);
	delwin(playersWin);
	return numberOfPlayers;
}
std::string MenuManager::getTypeGame(){
	int selectedMode;
	WINDOW* playersWin = newwin(10, 40, 5, 5);
	box(playersWin, 0, 0);

	// Window for picking the game mode
	mvwprintw(playersWin, 1, 1, "Pick Game Mode:");
	mvwprintw(playersWin, 2, 3, "1 - Endless");
	mvwprintw(playersWin, 3, 3, "2 - Duel");
	mvwprintw(playersWin, 4, 3, "3 - Royal");
	mvwprintw(playersWin, 6, 1, "Enter your choice: ");
	wrefresh(playersWin);
	
	// Input for game mode
	echo();
	wscanw(playersWin, "%d", &selectedMode);
	noecho();

	// Validate game mode selection
	std::string mode;
	switch (selectedMode) {
		case 1:
			mode = "Endless";
			break;
		case 2:
			mode = "Duel";
			break;
		case 3:
			mode = "Royal";
			break;
		default:
			mvwprintw(playersWin, 8, 1, "Invalid mode. Defaulting to Endless.");
			mode = "Endless";
			break;
	wrefresh(playersWin);
	wgetch(playersWin);
	delwin(playersWin);
	return mode;
	}
}

MenuManager::~MenuManager(){
    for (auto& menu : getMenus())
        delete menu;
}
