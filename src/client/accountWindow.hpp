#ifndef ACCOUNT_MANAGER_HPP
#define ACCOUNT_MANAGER_HPP

#include "bdd.hpp"
#include "Logger.hpp"
#include <string>
#include <ncurses.h> // Pour l'utilisation de `WINDOW`

class AccountManager {
private:
    DatabaseManager& db;          // Reference to the database manager
    std::string loggedInUsername; // Store the currently logged-in username

public:
    explicit AccountManager(DatabaseManager& database);

    void createAccount(WINDOW* parentWindow);

    bool handleLogin(WINDOW* parentWindow);

    const std::string& getLoggedInUsername() const;
};

#endif // ACCOUNT_MANAGER_HPP
