#include "../include/serverDB.hpp"

ServerDB::ServerDB():Server(DB_SERVER_PORT){
	addLogs("### ServerDB ###");
}

statusInternetCode ServerDB::handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index){
	index++;// TEST to get rid of warning
	if (request == "New Account") {
		std::string username, password;	
		args >> username >> password;
		if (db.createUser(username, password)){
			data << statusInternetCode::SUCCESS_OK;
			return statusInternetCode::SUCCESS_OK;
		}
		else{
			data << statusInternetCode::NOT_FOUND;
			return statusInternetCode::NOT_FOUND;
		}
	} 
	else if (request == "Get Account"){
		std::string username, password;	
		args >> username >> password;
		if (db.verifyAccount(username, password)){
			//usernames.push_back(username);
			data << statusInternetCode::SUCCESS_OK;
			return statusInternetCode::SUCCESS_OK;
		}
		else{
			data << statusInternetCode::NOT_FOUND;
			return statusInternetCode::NOT_FOUND;
		}
	}
    else if (request == "New Friend") {
        std::string username1, username2;
        args >> username1 >> username2;

        if (db.addFriend(username1, username2)) {
            data << statusInternetCode::SUCCESS_OK;
            return statusInternetCode::SUCCESS_OK;
        }

        auto friendsList = db.retrieveFriends(username2);
        if (!friendsList.empty()) { // Vérifie si username2 a des amis
            data << statusInternetCode::BAD_REQUEST;
            return statusInternetCode::BAD_REQUEST;
        }

        data << statusInternetCode::NOT_FOUND;
        return statusInternetCode::NOT_FOUND;
    }
    else if (request == "Del Friend") {
        std::string username1, username2;
        args >> username1 >> username2;

        // Vérifie si username2 est bien dans la liste des amis de username1
        auto friendsList = db.retrieveFriends(username1);
        bool isFriend = std::find(friendsList.begin(), friendsList.end(), username2) != friendsList.end();

        if (!isFriend) {
            data << statusInternetCode::BAD_REQUEST;  // username2 n'est pas un ami de username1
            return statusInternetCode::BAD_REQUEST;
        }

        // Maintenant qu'on est sûr que c'est bien un ami, on tente de le supprimer
        if (db.removeFriend(username1, username2)) {
            data << statusInternetCode::SUCCESS_OK;
            return statusInternetCode::SUCCESS_OK;
        }

        data << statusInternetCode::NOT_FOUND; // Juste au cas où l'utilisateur disparaît entre-temps
        return statusInternetCode::NOT_FOUND;
    }


    else if (request == "Get Friends"){
		std::string username;
		args >> username;
		std::vector<std::string> friendsList = db.retrieveFriends(username);
		data << friendsList;
		return statusInternetCode::SUCCESS_OK;
	} 
	else if (request == "Get Chat") {
		//db.getMessages(std::forward<Args>(args)...); //TOCHECK
	}
    else if (request == "Update score for LB") {
        std::string username;
        int score;
        args >> username >> score;

        db.updateLeaderboard(username, score);

        return statusInternetCode::SUCCESS_OK;
    }
    else if (request == "Get LB") {
        auto leaderboard = db.getLeaderboardForEndless();

        for (const auto& entry : leaderboard)
        {
            data << entry.first << entry.second;  // username + score
        }

		return statusInternetCode::SUCCESS_OK;

    }
	data << statusInternetCode::NOT_FOUND;
	return statusInternetCode::NOT_FOUND;
}

ServerDB::~ServerDB(){}
