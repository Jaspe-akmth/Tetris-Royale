#include "../include/menu.hpp"

Menu::Menu(const std::string& name, const std::vector<std::pair<std::string, std::function<void()>>>& menuItems, WINDOW* win) : name(name), window(win){
	//TEST
	std::vector<ITEM*> testItems = { new_item("Test Item", ""), nullptr };

	if (testItems[0] == nullptr) {
		Logger::add("Error: new_item returned nullptr");
		return;
	}

	// Log before calling new_menu to check the data
	Logger::add("testItems[0] address: " + std::to_string(reinterpret_cast<uintptr_t>(testItems[0])));

	menu = new_menu(testItems.data());
	Logger::add("Nique");
	if (menu == nullptr) {
		Logger::add("Failed to create menu with new_menu.");
		return;
	}

	Logger::add("Menu created successfully.");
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
	for (size_t i = 0; i < items.size() - 1; ++i) {
		if (items[i] == nullptr) {
    		Logger::add("Warning: Null ITEM* at index " + std::to_string(i));
		} 
		else {
			Logger::add("ITEM* at index " + std::to_string(i) + " has address: " + std::to_string(reinterpret_cast<uintptr_t>(items[i])));
    	}
	}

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
