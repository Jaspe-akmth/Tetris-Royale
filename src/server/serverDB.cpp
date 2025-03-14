#include "../include/serverDB.hpp"

ServerDB::ServerDB():Server(DB_SERVER_PORT){
    addLogs("### ServerDB ###");
}

StatusInternetCode ServerDB::handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index){
    index++;// TEST to get rid of warning
    if (request == "New Account") {
        std::string username, password;
        args >> username >> password;
        if (db.createUser(username, password)){
            data << StatusInternetCode::SUCCESS_OK;
            return StatusInternetCode::SUCCESS_OK;
        }
        else{
            data << StatusInternetCode::NOT_FOUND;
            return StatusInternetCode::NOT_FOUND;
        }
    }
    else if (request == "Get Account"){
        std::string username, password;
        args >> username >> password;
        if (db.verifyAccount(username, password)){
            //usernames.push_back(username);
            data << StatusInternetCode::SUCCESS_OK;
            return StatusInternetCode::SUCCESS_OK;
        }
        else{
            data << StatusInternetCode::NOT_FOUND;
            return StatusInternetCode::NOT_FOUND;
        }
    }
    else if (request == "New Friend") {
        std::string username1, username2;
        args >> username1 >> username2;

        if (db.addFriend(username1, username2)) {
            data << StatusInternetCode::SUCCESS_OK;
            return StatusInternetCode::SUCCESS_OK;
        }

        auto friendsList = db.retrieveFriends(username2);
        if (!friendsList.empty()) {
            data << StatusInternetCode::BAD_REQUEST;
            return StatusInternetCode::BAD_REQUEST;
        }

        data << StatusInternetCode::NOT_FOUND;
        return StatusInternetCode::NOT_FOUND;
    }
    else if (request == "Del Friend") {
        std::string username1, username2;
        args >> username1 >> username2;

        auto friendsList = db.retrieveFriends(username1);
        bool isFriend = std::find(friendsList.begin(), friendsList.end(), username2) != friendsList.end();

        if (!isFriend) {
            data << StatusInternetCode::BAD_REQUEST;
            return StatusInternetCode::BAD_REQUEST;
        }

        if (db.removeFriend(username1, username2)) {
            data << StatusInternetCode::SUCCESS_OK;
            return StatusInternetCode::SUCCESS_OK;
        }

        data << StatusInternetCode::NOT_FOUND;
        return StatusInternetCode::NOT_FOUND;
    }
    else if (request == "Get Friends"){
        std::string username;
        args >> username;
        std::vector<std::string> friendsList = db.retrieveFriends(username);
        data << friendsList;
        return StatusInternetCode::SUCCESS_OK;
    }
    else if (request == "Send Message") {
        std::string sender, message;
        args >> sender >> message;
        db.sendMessage(sender, message);
        data << StatusInternetCode::SUCCESS_OK;
        return StatusInternetCode::SUCCESS_OK;
    }

    else if (request == "Get Chat") {
        std::vector<std::pair<std::string, std::string>> chatMessages = db.getMessages();

        for (const auto& msg : chatMessages) {
            data << msg.first << msg.second;
        }

        return StatusInternetCode::SUCCESS_OK;
    }


    else if (request == "Update score for LB") {
        std::string username;
        int score;
        args >> username >> score;
        db.updateLeaderboard(username, score);
        return StatusInternetCode::SUCCESS_OK;
    }
    else if (request == "Get LB") {
        auto leaderboard = db.getLeaderboardForEndless();
        for (const auto& entry : leaderboard) {
            data << entry.first << entry.second;  // username + score
        }
        return StatusInternetCode::SUCCESS_OK;
    }
    data << StatusInternetCode::NOT_FOUND;
    return StatusInternetCode::NOT_FOUND;
}

ServerDB::~ServerDB(){}
