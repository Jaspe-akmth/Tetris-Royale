#pragma once
#include <string>
#include <vector>

class User{
    private:
        std::string pseudo;
        std::string password;
        std::vector<User> friendsList;
        int id;
    public:
        User();
        User(std::string pseudo, std::string password);
        ~User();

        void addFriend(int idPlayer);
        void removeFriend(int idPlayer);
};