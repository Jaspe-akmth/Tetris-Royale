#include "user.hpp"

User::User() : password(""), username(""), id(-1), dbManager(nullptr) {
}

User::User(std::string pseudo, std::string password, DatabaseManager *dbManager)
    : username(std::move(pseudo)), password(std::move(password)), dbManager(dbManager), id(-1) {
}

std::string User::getUsername() {
    return username;
}

void User::addFriend(WINDOW *window) {
    std::string friendUsername;

    int height, width;
    getmaxyx(window, height, width); // Get window dimensions
    WINDOW *inputWin = newwin(3, width - 2, height - 3, 1); // Create a new window for input

    // Draw a box around the input window
    box(inputWin, 0, 0);
    mvwprintw(inputWin, 1, 1, "Enter friend's username: ");
    wrefresh(inputWin);

    char input[100]; // Temporary buffer for user input
    mvwgetnstr(inputWin, 1, 25, input, sizeof(input) - 1); // Move to the correct position in the window
    friendUsername = input;

    werase(inputWin);
    wrefresh(inputWin);
    delwin(inputWin); // Delete the input window

    if (dbManager) {
        if (dbManager->addFriend(username, friendUsername)) {
            friendsList.push_back(friendUsername); // Update the list locally
            mvwprintw(window, height - 2, 1, "%s added to friends list.", friendUsername.c_str());
        } else if (!dbManager->userExists(friendUsername)) {
            mvwprintw(window, height - 2, 1, "Error: User %s does not exist.", friendUsername.c_str());
        } else if (friendUsername == username) {
            mvwprintw(window, height - 2, 1, "Error: You cannot add yourself as a friend.");
        }
    } else {
        mvwprintw(window, height - 2, 1, "DatabaseManager not initialized.");
    }

    wrefresh(window);

    getch();

    mvwprintw(window, height - 2, 1, "                                           "); // Clear the message line
    wrefresh(window);
}

void User::removeFriend(WINDOW *window) {
    std::string friendUsername;

    // Clear the bottom area of the window for the prompt and input
    int height, width;
    getmaxyx(window, height, width); // Get window dimensions
    WINDOW *inputWin = newwin(3, width - 2, height - 3, 1); // Create a new window for input

    // Draw a box around the input window
    box(inputWin, 0, 0);
    mvwprintw(inputWin, 1, 1, "Enter friend's username to remove: ");
    wrefresh(inputWin);

    char input[100]; // Temporary buffer for user input
    mvwgetnstr(inputWin, 1, 25, input, sizeof(input) - 1); // Move to the correct position in the window
    friendUsername = input;

    // Clear the input window after reading the username
    werase(inputWin);
    wrefresh(inputWin);
    delwin(inputWin); // Delete the input window

    if (dbManager) {
        if (dbManager->removeFriend(username, friendUsername)) {
            friendsList.erase(std::remove(friendsList.begin(), friendsList.end(), friendUsername), friendsList.end());
            mvwprintw(window, height - 2, 1, "%s removed from friends list.", friendUsername.c_str());
        } else if (!dbManager->userExists(friendUsername)) {
            mvwprintw(window, height - 2, 1, "Error: User %s does not exist.", friendUsername.c_str());
        } else if (friendUsername == username) {
            mvwprintw(window, height - 2, 1, "Error: You cannot remove yourself as a friend.");
        }
    } else {
        mvwprintw(window, height - 2, 1, "DatabaseManager not initialized.");
    }

    wrefresh(window);

    getch();

    mvwprintw(window, height - 2, 1, "                                           "); // Clear the message line
    wrefresh(window);
}

User::~User() {
};
