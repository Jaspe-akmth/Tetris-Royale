#ifndef ACCOUNT_MANAGER_HPP
#define ACCOUNT_MANAGER_HPP

#include "bdd.hpp"
#include "user.hpp"
#include "Logger.hpp"
#include <string>
#include <ncurses.h> // Pour l'utilisation de `WINDOW`

class AccountManager {
private:
    DatabaseManager& db;          // Reference to the database manager
    User* currentUser; // Store the currently logged-in user

public:
    explicit AccountManager(DatabaseManager& database);

    void createAccount(WINDOW* parentWindow);

    bool handleLogin(WINDOW* parentWindow);

    User* getCurrentUser() const;
};

#endif // ACCOUNT_MANAGER_HPP
