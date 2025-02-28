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
	}	
	wrefresh(playersWin);
	wgetch(playersWin);
	delwin(playersWin);
	return mode;
}

std::pair<std::string, std::string> MenuManager::accountForm(){
	std::string username;
	std::string password;
	FIELD *fields[5];
    fields[0] = new_field(1, 20, 4, 18, 0, 0); // Username label
    fields[1] = new_field(1, 20, 6, 18, 0, 0); // Empty input field
    fields[2] = new_field(1, 20, 8, 18, 0, 0); // Password label
    fields[3] = new_field(1, 20, 10, 18, 0, 0); // Empty input field
    fields[4] = NULL; // End of field array
	// Set initial text for fields
    set_field_buffer(fields[0], 0, "Username :");  // Static text in the first field
    set_field_buffer(fields[2], 0, "Password :");  // Static text in the third field
    set_field_buffer(fields[1], 0, "");            // Empty field for username input
    set_field_buffer(fields[3], 0, "");            // Empty field for password input

    // Set field options for non-editable label fields
    field_opts_off(fields[0], O_EDIT);  // Disable editing for the "Username :" field
    field_opts_off(fields[2], O_EDIT);  // Disable editing for the "Password :" field

    // Set field options for editable input fields
    set_field_back(fields[1], A_UNDERLINE); // Display with an underline for input field
    field_opts_on(fields[1], O_EDIT);       // Enable editing for the username input field

    set_field_back(fields[3], A_UNDERLINE); // Display with an underline for input field
    field_opts_on(fields[3], O_EDIT);       // Enable editing for the password input field

	//validation option
	set_field_type(fields[1], TYPE_ALNUM);
	set_field_type(fields[3], TYPE_ALNUM);

    // Create form
    FORM *form = new_form(fields);
	// Set windows for form
    set_form_win(form, stdscr); // Use standard screen
    set_form_sub(form, derwin(stdscr, 14, 50, 4, 4)); // Subwindow for form
    post_form(form);
    refresh();
	int ch; 
    set_current_field(form, fields[1]);
	bool isSubmitted = false;

    while ((ch = getch()) != KEY_F(1) && !isSubmitted) { // Exit on F1
        switch (ch) {
            case KEY_DOWN: // Navigate to the next field
                form_driver(form, REQ_NEXT_FIELD);
                form_driver(form, REQ_NEXT_FIELD);
                form_driver(form, REQ_END_LINE);  // Move cursor to end of line
                break;
            case KEY_UP: // Navigate to the previous field
                form_driver(form, REQ_PREV_FIELD);
                form_driver(form, REQ_PREV_FIELD);
                form_driver(form, REQ_END_LINE);
                break;
            case KEY_LEFT: // Move cursor to the left
                form_driver(form, REQ_PREV_CHAR);
                break;
            case KEY_RIGHT: // Move cursor to the right           
                form_driver(form, REQ_NEXT_CHAR);
                break;
            case KEY_BACKSPACE: // Delete character to the left
                form_driver(form, REQ_DEL_PREV);
                break;
            case '\n':
				form_driver(form, REQ_NEXT_FIELD);
				form_driver(form, REQ_PREV_FIELD);
                form_driver(form, REQ_VALIDATION);
				username = field_buffer(fields[1], 0);
				password = field_buffer(fields[3], 0);
				Logger::add("Username: " + username + " Password: " + password);
				if (username.empty() || password.empty()){
					Logger::add("Username or password is empty");
				}
				else{
					isSubmitted = true;
				}
				break;
			default:
                form_driver(form, ch); // Process regular input
                break;
        }
    }

	// Cleanup
    unpost_form(form);
    for (int i = 0; fields[i]; ++i) {
        free_field(fields[i]);
    }
    free_form(form);
    wclear(stdscr);
    wrefresh(stdscr);   
	return std::make_pair(username, password);
}
 

MenuManager::~MenuManager(){
    for (auto& menu : getMenus())
        delete menu;
}
