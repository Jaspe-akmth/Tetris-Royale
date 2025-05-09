#include "../include/serverDB.hpp"

ServerDB::ServerDB():Server(DB_SERVER_PORT){
    addLogs("### ServerDB ###");
}

StatusInternetCode ServerDB::handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index){
    index++;// TEST to get rid of warning
    if (request == "New Account") {
        std::string username, password;
        args >> username >> password;
        if (db.userExists(username)) {
            data << StatusInternetCode::BAD_REQUEST;
            return StatusInternetCode::BAD_REQUEST;
        }
        if (db.createUser(username, password)){
            data << StatusInternetCode::SUCCESS_OK;
            return StatusInternetCode::SUCCESS_OK;
        }
        else{
            data << StatusInternetCode::NOT_FOUND;
            return StatusInternetCode::NOT_FOUND;
        }
    }
    else if (request == "Check Username") {
        std::cerr << "CHECKING USERNAME" << std::endl;
        std::string username;
        args >> username;
        bool check = db.userExists(username);
        std::cerr << check << std::endl;
        if (!check){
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
        std::string responseType = "FRIENDS";
        std::string username;
        args >> username;
        std::cout << "USERNAME: " << username << std::endl;
        std::vector<std::string> friendsList = db.retrieveFriends(username);
        data << responseType << friendsList;
        return StatusInternetCode::SUCCESS_OK;
    }
    else if (request == "Send Chat") {
        std::string message, username;
        args >> message >> username;
        if (db.sendMessage(message, username))
        {
            data << StatusInternetCode::SUCCESS_OK;
            return StatusInternetCode::SUCCESS_OK;
        }
        else
        {
            data << StatusInternetCode::NOT_FOUND;
            return StatusInternetCode::NOT_FOUND;
        }
    }
    else if (request == "Get Chat") {
        std::string responseType = "CHAT";
        data << responseType;

        std::vector<std::pair<std::string, std::string>> messages = db.getMessages();
        data << static_cast<sf::Uint32>(messages.size());
        for (const std::pair<std::string, std::string>& messageData : messages)
        {
            std::string username = std::get<0>(messageData);
            std::string message = std::get<1>(messageData);

            data << username << message;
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
        std::string responseType = "LB";
        data << responseType;

        std::vector<std::pair<std::string, int>> leaderboard = db.getLeaderboardForEndless();
        data << static_cast<sf::Uint32>(leaderboard.size());
        for (const auto& entry : leaderboard) {
            data << entry.first << entry.second;  // Serialize each pair (string and int)
        }

        return StatusInternetCode::SUCCESS_OK;
    }
    data << StatusInternetCode::NOT_FOUND;
    return StatusInternetCode::NOT_FOUND;
}

ServerDB::~ServerDB(){}
