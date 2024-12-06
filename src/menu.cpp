#include <menu.h>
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
    Menu(const std::string& name, const std::vector<std::string>& menuItems, WINDOW* win) : name(name), window(win) {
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

    // Destructor to clean up allocated memory
    ~Menu() {
        for (auto& item : items) {
            free_item(item);
        }
        free_menu(menu);
    }

    // Display the menu name at the top
    void displayMenuName(int start_x, bool highlight = false) {
        if (highlight) {
            wattron(window, A_REVERSE); // Highlight selected menu
        }
        mvwprintw(window, 1, start_x, "%s", name.c_str());
        if (highlight) {
            wattroff(window, A_REVERSE);
        }
    }
};

class MenuManager {
private:
    std::vector<Menu*> menus;
    size_t current_menu_index = 0;
    WINDOW* menuWindow;

public:
    // Constructor
    MenuManager(WINDOW* win) : menuWindow(win) {}

    // Add a new menu
    void addMenu(Menu* menu) {
        menus.push_back(menu);
    }
    // Initialize the menus
    void initializeMenus() {
        if (menus.empty()) return; // Ensure there are menus to initialize

        // Post the first menu only
        post_menu(menus[0]->menu);
        wrefresh(menus[0]->subwindow);

        // Refresh the parent menu window
        wrefresh(menuWindow);
    }

    // Display menu names with the selected one highlighted
    void displayMenuNames() {
        int start_x = 2; // Starting X coordinate for the menu names
        for (size_t i = 0; i < menus.size(); ++i) {
            bool highlight = (i == current_menu_index);
            menus[i]->displayMenuName(start_x, highlight);
            start_x += 15; // Spacing between menu names
        }
        wrefresh(menuWindow);
    }

    void switchMenu(int number){
        unpost_menu(menus[current_menu_index]->menu);
        wclear(menus[current_menu_index]->subwindow); // Clear the current subwindow
        wrefresh(menus[current_menu_index]->subwindow);

        current_menu_index = (current_menu_index + number) % menus.size();

        post_menu(menus[current_menu_index]->menu);
        wrefresh(menus[current_menu_index]->subwindow); // Refresh the new subwindow

    }

    // Handle menu navigation
    void handleNavigation(int ch) {
        switch (ch) {
            case KEY_RIGHT: // Switch to the next menu
            switchMenu(1);
            break;

        case KEY_LEFT: // Switch to the previous menu
            switchMenu(-1);
            break;
        case KEY_DOWN: // Navigate down within the current menu
            menu_driver(menus[current_menu_index]->menu, REQ_DOWN_ITEM);
            break;
        case KEY_UP: // Navigate up within the current menu
            menu_driver(menus[current_menu_index]->menu, REQ_UP_ITEM);
            break;
        }
        wrefresh(menuWindow);
        displayMenuNames();

    }
    // Corrected getter for menus
    const std::vector<Menu*>& getMenus() const {
        return menus;  // Return reference to the vector of Menu pointers
    }

    // Getter for current menu index
    int getCurrentMenuIndex() const {
        return current_menu_index;
    }
};
