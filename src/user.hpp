#pragma once
#include <string>
#include <vector>

// #include "player.hpp"  //Circular dependencies


class User{
    private:
        std::string pseudo;
        std::string password;
        std::vector<User> friendsList;
        int id;
    public:
        User();
        User(std::string pseudo, std::string password);

        void addFriend(int idPlayer);
        void removeFriend(int idPlayer);


        ~User();
};