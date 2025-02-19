#ifndef ACCOUNT_MANAGER_HPP
#define ACCOUNT_MANAGER_HPP


#include "bdd.hpp"
#include "Logger.hpp"

class AccountManager {
private:
    DatabaseManager& db; // Reference to the database manager
public:
    explicit AccountManager(DatabaseManager& database) : db(database) {}

    void createAccount(WINDOW* parentWindow) {
        int height = 10, width = 40, startY = 5, startX = 5;
        WINDOW* inputWindow = newwin(height, width, startY, startX);

        wclear(inputWindow);
        box(inputWindow, 0, 0);
        mvwprintw(inputWindow, 1, 2, "Enter Username:");
        mvwprintw(inputWindow, 3, 2, "Enter Password:");
        mvwprintw(inputWindow, 8, 2, "Press ENTER to submit");
        wrefresh(inputWindow);

        char username[30];
        char password[30];

        // Retrieve input
        mvwgetnstr(inputWindow, 2, 2, username, sizeof(username) - 1);
        mvwgetnstr(inputWindow, 4, 2, password, sizeof(password) - 1);

        // Database operation
        bool success = db.createUser(username, password);
        if (success) {
            Logger::add("Account created successfully!\n");
            mvwprintw(inputWindow, 6, 2, "Account created successfully!");
        } else {
            Logger::add("Failed to create account. Username might already exist.\n");
            mvwprintw(inputWindow, 6, 2, "Username already exists.");
        }

        // Await user action
        wrefresh(inputWindow);
        wgetch(inputWindow);

        // Cleanup
        wclear(inputWindow);
        wrefresh(inputWindow);
        delwin(inputWindow);
    }

    // Other features like login can also go here:
    bool handleLogin(WINDOW* parentWindow) {
        // Create window for login input
        bool answer;
        int height = 10, width = 40, startY = 5, startX = 5;
        WINDOW* inputWindow = newwin(height, width, startY, startX);

        box(inputWindow, 0, 0); // Add box around the window
        mvwprintw(inputWindow, 1, 2, "Enter Username:");
        mvwprintw(inputWindow, 3, 2, "Enter Password:");
        mvwprintw(inputWindow, 8, 2, "Press ENTER to submit");
        wrefresh(inputWindow); // Refresh to show updates

        // Buffers for username and password
        char username[30];
        char password[30];

        // Get the username and password from the user
        mvwgetnstr(inputWindow, 2, 2, username, sizeof(username) - 1);
        mvwgetnstr(inputWindow, 4, 2, password, sizeof(password) - 1);

        // Attempt to log in using the database
        bool loginSuccess = db.verifyAccount(username, password);
        if (loginSuccess) {
            std::string successMessage = "Welcome back, " + std::string(username) + "!";
            mvwprintw(inputWindow, 6, 2, successMessage.c_str());
            Logger::add("User " + std::string(username) + " logged in successfully.");
            answer = true;
        } else {
            mvwprintw(inputWindow, 6, 2, "Invalid username or password.");
            Logger::add("Login failed: Invalid credentials for username " + std::string(username));
            answer = false;
        }

        // Wait for the user to press a key
        wrefresh(inputWindow);
        wgetch(inputWindow);

        // Cleanup the input window
        wclear(inputWindow);
        wrefresh(inputWindow);
        delwin(inputWindow);
        return answer;
    }


};

#endif // ACCOUNT_MANAGER_HPP