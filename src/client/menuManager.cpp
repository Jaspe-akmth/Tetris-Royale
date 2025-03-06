#include "../include/menuManager.hpp"
#include <cstring>
#define spaceBetweenNameMenu 12
void trim_trailing_whitespace(std::string& str);

MenuManager::MenuManager(WINDOW* win) : menuWindow(win)
{
}

void MenuManager::addMenu(Menu* menu)
{
    menus.push_back(menu);
}

void MenuManager::initializeMenus()
{
    if (menus.empty()) return;

    post_menu(menus[0]->menu);

    wrefresh(menus[0]->subwindow);
    wrefresh(menuWindow);
}

void MenuManager::displayMenuNames()
{
    int x = 2;
    for (size_t i = 0; i < menus.size(); ++i)
    {
        bool highlight = (i == current_menu_index);
        menus[i]->displayMenuName(x, highlight);

        x += spaceBetweenNameMenu;
    }
    wrefresh(menuWindow);
}

void MenuManager::switchMenu(int number)
{
    unpost_menu(menus[current_menu_index]->menu);
    wclear(menus[current_menu_index]->subwindow);
    wrefresh(menus[current_menu_index]->subwindow);

    current_menu_index = (current_menu_index + number) % menus.size();

    post_menu(menus[current_menu_index]->menu);
    wrefresh(menus[current_menu_index]->subwindow);
}

void MenuManager::handleNavigation(int ch)
{
    switch (ch)
    {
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

const std::vector<Menu*>& MenuManager::getMenus() const
{
    return menus;
}

int MenuManager::getNumberPlayer()
{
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
    if (numberOfPlayers < 1 || numberOfPlayers > 9)
    {
        mvwprintw(playersWin, 3, 1, "Invalid input. Defaulting to 1 player.");
        numberOfPlayers = 1;
    }
    else
    {
        mvwprintw(playersWin, 3, 1, "Selected %d player(s).", numberOfPlayers);
    }

    wrefresh(playersWin);
    wgetch(playersWin);
    delwin(playersWin);
    return numberOfPlayers;
}

std::string MenuManager::getTypeGame()
{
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
    switch (selectedMode)
    {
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

void MenuManager::matchmaking(std::vector<std::string> usernames)
{
    WINDOW* matchmakingScreen = newwin(10, 40, 5, 5);
    mvwprintw(matchmakingScreen, 1, 18, "Waiting for players...");
}

std::pair<std::string, std::string> MenuManager::accountForm()
{
    std::string username;
    std::string password;
    std::vector<FIELD*> fields;

    for (int i = 0; i < 2; ++i)
    {
        // Set initial text for fields
        fields.push_back(new_field(1, 32, 6 + 4 * i, 18, 0, 0));
        set_field_buffer(fields[i], 0, "");
        // Set field options for editable input fields
        set_field_back(fields[i], A_UNDERLINE); // Display with an underline for input field
        field_opts_on(fields[i], O_EDIT); // Enable editing for the username input field
        // Validation option
        set_field_type(fields[i], TYPE_ALNUM);
    }
    fields.push_back(NULL); // End of field array

    // Create form
    FORM* form = new_form(fields.data());
    // Set windows for form
    set_form_win(form, stdscr); // Use standard screen
    WINDOW* formSubWind = derwin(stdscr, 14, 50, 0, 0);
    set_form_sub(form, formSubWind); // Subwindow for form

    // Display Form
    post_form(form);
    mvwprintw(formSubWind, 4, 18, "Username :");
    mvwprintw(formSubWind, 8, 18, "PassWord :");
    wrefresh(stdscr);
    wrefresh(formSubWind);

    int ch;
    set_current_field(form, fields[0]);
    bool isSubmitted = false;

    while (!isSubmitted && (ch = getch()) != KEY_F(1))
    {
        // Exit on F1
        switch (ch)
        {
        case '\t':
        case KEY_DOWN: // Navigate to the next field
            if (form_driver(form, REQ_NEXT_FIELD) == E_INVALID_FIELD)
            {
                mvprintw(12, 18, "Invalid character in username or password");
                break;
            }
            mvprintw(12, 18, "  															 ");
            form_driver(form, REQ_END_LINE); // Move cursor to end of line
            break;
        case KEY_BTAB:
        case KEY_UP: // Navigate to the previous field
            if (form_driver(form, REQ_PREV_FIELD) == E_INVALID_FIELD)
            {
                mvprintw(12, 18, "Invalid character in username or password");
                break;
            }
            mvprintw(12, 18, "  															 ");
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
            if (form_driver(form, REQ_VALIDATION) == E_INVALID_FIELD)
            {
                mvprintw(12, 18, "Invalid character in username or password");
                break;
            }

            username = field_buffer(fields[0], 0);
            password = field_buffer(fields[1], 0);
            trim_trailing_whitespace(username);
            trim_trailing_whitespace(password);

            if (password.empty() || username.empty())
            {
                mvprintw(12, 18, "Username or password is empty");
                wrefresh(stdscr);
            }
            else
            {
                isSubmitted = true;
            }
            break;
        default:
            form_driver(form, ch); // Process regular input (display it)
            break;
        }
    }

    // Cleanup
    unpost_form(form);
    for (FIELD* field : fields)
    {
        free_field(field);
    }
    free_form(form);
    clear();
    switchMenu(0); //To refresh the menu
    Logger::add("Forms Done");
    return std::make_pair(username, password);
}

std::string MenuManager::manageFriendsForm()
{
    std::string username;
    std::vector<FIELD*> fields;

    fields.push_back(new_field(1, 32, 6, 18, 0, 0));
    set_field_buffer(fields[0], 0, "");
    set_field_back(fields[0], A_UNDERLINE);
    field_opts_on(fields[0], O_EDIT);
    set_field_type(fields[0], TYPE_ALNUM);
    fields.push_back(NULL);

    FORM* form = new_form(fields.data());
    set_form_win(form, stdscr);
    WINDOW* formSubWind = derwin(stdscr, 14, 50, 0, 0);
    set_form_sub(form, formSubWind);

    post_form(form);
    mvwprintw(formSubWind, 4, 18, "Enter your friend's username :");
    wrefresh(stdscr);
    wrefresh(formSubWind);

    int ch;
    set_current_field(form, fields[0]);
    bool isSubmitted = false;

    while (!isSubmitted && (ch = getch()) != KEY_F(1))
    {
        switch (ch)
        {
        case '\t':
        case KEY_DOWN: // Navigate to the next field
            if (form_driver(form, REQ_NEXT_FIELD) == E_INVALID_FIELD)
            {
                mvprintw(12, 18, "Invalid character in username or password");
                break;
            }
            mvprintw(12, 18, "  															 ");
            form_driver(form, REQ_END_LINE); // Move cursor to end of line
            break;
        case KEY_BTAB:
        case KEY_UP: // Navigate to the previous field
            if (form_driver(form, REQ_PREV_FIELD) == E_INVALID_FIELD)
            {
                mvprintw(12, 18, "Invalid character in username or password");
                break;
            }
            mvprintw(12, 18, "  															 ");
            form_driver(form, REQ_END_LINE);
            break;
        case KEY_LEFT:
            form_driver(form, REQ_PREV_CHAR);
            break;
        case KEY_RIGHT:
            form_driver(form, REQ_NEXT_CHAR);
            break;
        case KEY_BACKSPACE:
            form_driver(form, REQ_DEL_PREV);
            break;
        case '\n':
            if (form_driver(form, REQ_VALIDATION) == E_INVALID_FIELD)
            {
                mvprintw(12, 18, "Invalid character in username or password");
                break;
            }

            username = field_buffer(fields[0], 0);
            trim_trailing_whitespace(username);

            if (username.empty())
            {
                mvprintw(12, 18, "Username is empty");
                wrefresh(stdscr);
            }
            else
            {
                isSubmitted = true;
            }
            break;
        default:
            form_driver(form, ch);
            break;
        }
    }

    unpost_form(form);
    for (FIELD* field : fields)
    {
        free_field(field);
    }
    free_form(form);
    clear();
    switchMenu(0);
    Logger::add("Forms Done");
    return username;
}

void MenuManager::displayFriendsList(std::vector<std::string> friendUsernames)
{
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);

    // Create a fullscreen window
    WINDOW* friendsWin = newwin(maxY, maxX, 0, 0);
    box(friendsWin, 0, 0);

    mvwprintw(friendsWin, 1, (maxX / 2) - 7, "Friends List");
    wrefresh(friendsWin);

    // Display each friend's username
    int startY = 3;
    for (size_t i = 0; i < friendUsernames.size(); ++i)
    {
        mvwprintw(friendsWin, startY + i, 5, "%zu. %s", i + 1, friendUsernames[i].c_str());
    }

    //"Back" button
    mvwprintw(friendsWin, maxY - 2, (maxX / 2) - 2, "[Back]");
    wrefresh(friendsWin);

    int ch;
    bool goBack = false;
    while (!goBack)
    {
        ch = wgetch(friendsWin);
        switch (ch)
        {
        case '\n': // Enter key to go back
        case 'q':  // 'q' key for quick exit
            goBack = true;
            break;
        default:
            break;
        }
    }

    werase(friendsWin);
    wrefresh(friendsWin);
    delwin(friendsWin);
    switchMenu(0);
}


void MenuManager::displayError(std::string errorMessage)
{
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);

    int width = errorMessage.size() + 4;
    int height = 5;
    int startY = (maxY - height) / 2;
    int startX = (maxX - width) / 2;

    WINDOW* errorWin = newwin(height, width, startY, startX);
    box(errorWin, 0, 0);

    // Print the error message in the center of the window
    mvwprintw(errorWin, 2, 2, "%s", errorMessage.c_str());
    wrefresh(errorWin);

    napms(2000);

    werase(errorWin);
    wrefresh(errorWin);
    delwin(errorWin);

    wrefresh(menuWindow);
}

MenuManager::~MenuManager()
{
    for (auto& menu : getMenus())
        delete menu;
}

void trim_trailing_whitespace(std::string& str)
{
    // Find the last character that is not a whitespace
    size_t endpos = str.find_last_not_of(" \t\n\r\f\v");

    // If there is any non-whitespace character
    if (endpos != std::string::npos)
    {
        str = str.substr(0, endpos + 1); // Remove the trailing whitespaces
    }
    else
    {
        str.clear(); // If the string contains only whitespace, clear it
    }
}
