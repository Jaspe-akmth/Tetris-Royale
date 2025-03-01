#include "../include/user.hpp"

// Default constructor
User::User() : password(""), username(""), dbManager(nullptr) {
}

// Parameterized constructor
User::User(std::string pseudo, std::string password, DatabaseManager* dbManager)
    : username(std::move(pseudo)), password(std::move(password)), dbManager(dbManager) {
    retrieveFriends();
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
        if (!dbManager->userExists(friendUsername)) {
            mvwprintw(window, height - 2, 1, "Error: User %s does not exist.", friendUsername.c_str());
        } else if (friendUsername == username) {
            mvwprintw(window, height - 2, 1, "Error: You cannot add yourself as a friend.");
        } else if (std::find(friendsList.begin(), friendsList.end(), friendUsername) != friendsList.end()) {
            mvwprintw(window, height - 2, 1, "Error: %s is already your friend.", friendUsername.c_str());
        } else if (dbManager->addFriend(username, friendUsername)) {
            friendsList.push_back(friendUsername); // Update the list locally
            mvwprintw(window, height - 2, 1, "%s added to friends list.", friendUsername.c_str());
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

    int height, width;
    getmaxyx(window, height, width);
    WINDOW *inputWin = newwin(3, width - 2, height - 3, 1);

    box(inputWin, 0, 0);
    mvwprintw(inputWin, 1, 1, "Enter friend's username to remove: ");
    wrefresh(inputWin);

    char input[100]; // Temporary buffer for user input
    mvwgetnstr(inputWin, 1, 35, input, sizeof(input) - 1); // Move to the correct position in the window
    friendUsername = input;

    // Clear the input window after reading the username
    werase(inputWin);
    wrefresh(inputWin);
    delwin(inputWin); // Delete the input window

    if (dbManager) {
        if (!dbManager->userExists(friendUsername)) {
            mvwprintw(window, height - 2, 1, "Error: User %s does not exist.", friendUsername.c_str());
        } else if (friendUsername == username) {
            mvwprintw(window, height - 2, 1, "Error: You cannot remove yourself as a friend.");
        } else if (std::find(friendsList.begin(), friendsList.end(), friendUsername) == friendsList.end()) {
            mvwprintw(window, height - 2, 1, "Error: %s is already not your friend.", friendUsername.c_str());
        } else if (dbManager->removeFriend(username, friendUsername)) {
            friendsList.erase(std::remove(friendsList.begin(), friendsList.end(), friendUsername), friendsList.end());
            mvwprintw(window, height - 2, 1, "%s removed from friends list.", friendUsername.c_str());
        }
    } else {
        mvwprintw(window, height - 2, 1, "DatabaseManager not initialized.");
    }

    wrefresh(window);

    getch();

    mvwprintw(window, height - 2, 1, "                                           "); // Clear the message line
    wrefresh(window);
}

void User::retrieveFriends() {
    friendsList = dbManager->retrieveFriends(username);
}

void User::seeFriendsList(WINDOW* window) {
    werase(window);
    box(window, 0, 0);

    mvwprintw(window, 1, 1, "Your Friends List:");

    if (friendsList.empty()) {
        mvwprintw(window, 3, 1, "You have no friends added.");
    } else {
        for (size_t i = 0; i < friendsList.size(); ++i) {
            mvwprintw(window, 3 + i, 1, "- %s", friendsList[i].c_str());
        }
    }

    mvwprintw(window, getmaxy(window) - 2, 1, "Press any key to return.");
    wrefresh(window);
    wgetch(window);
    werase(window);
    wrefresh(window);
}


User::~User() {
};
