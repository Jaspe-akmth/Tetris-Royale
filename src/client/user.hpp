#pragma once
#include <string>
#include <vector>
#include <ncurses.h> // For use of WINDOW
#include <iostream>
#include <algorithm> // For std::remove
#include "bdd.hpp"
#include "menuManager.hpp"


class DatabaseManager;

class User{
    private:
        std::string username;
        std::string password;
        std::vector<std::string> friendsList;
        DatabaseManager* dbManager;

    public:
        User();
        User(std::string pseudo, std::string password, DatabaseManager* dbManager);
        ~User();

        std::string getUsername();
        void addFriend(WINDOW*);
        void removeFriend(WINDOW*);
        void retrieveFriends();
        void seeFriendsList(WINDOW*);
};