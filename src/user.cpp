#include "user.hpp"
using namespace std;

User::User(){
    password = "";
    pseudo = "";
    id = -1;
};
User::User(std::string pseudo, std::string password): pseudo(pseudo), password(password){
};

void User::addFriend(int idPlayer){

};

void User::removeFriend(int idPlayer){

};

User::~User(){

};