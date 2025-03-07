#include "../include/user.hpp"

// Default constructor
User::User() : password(""), username(""), dbManager(nullptr) {
}

// Parameterized constructor
User::User(std::string pseudo, std::string password, DatabaseManager* dbManager)
    : username(std::move(pseudo)), password(std::move(password)), dbManager(dbManager) {
}


std::string User::getUsername() {
    return username;
}

User::~User() {
};
