#include "menu.hpp"

class MenuManager {
private:
    std::vector<Menu*> menus;
    size_t current_menu_index = 0;
    WINDOW* menuWindow;

public:
    MenuManager(WINDOW* win);

    void addMenu(Menu* menu);

    void initializeMenus();

    void displayMenuNames();

    void switchMenu(int number);

    void handleNavigation(int ch);

    const std::vector<Menu*>& getMenus() const;

    int getCurrentMenuIndex() const;
    ~MenuManager();
};