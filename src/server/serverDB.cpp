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
		if (db.loginUser(username, password)){ 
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
		if(db.addFriend(username1, username2)){
			data << StatusInternetCode::SUCCESS_OK;
			return StatusInternetCode::SUCCESS_OK;
		}
		else{
			data << StatusInternetCode::NOT_FOUND;
			return StatusInternetCode::NOT_FOUND;
		}
	} 
	else if (request == "Del Friend") {
		std::string username1, username2;
		args >> username1 >> username2;
		if(db.removeFriend(username1, username2)){
			data << StatusInternetCode::SUCCESS_OK;
			return StatusInternetCode::SUCCESS_OK;
		}
		else{
			data << StatusInternetCode::NOT_FOUND;
			return StatusInternetCode::NOT_FOUND;
		}
	} 
	else if (request == "Get Friends"){
		std::string username;
		args >> username;
		std::vector<std::string> friendsList = db.retrieveFriends(username);
		data << friendsList;
		return StatusInternetCode::SUCCESS_OK;
	} 
	else if (request == "Get Chat") {
		//db.getMessages(std::forward<Args>(args)...); //TOCHECK
	} 
	else if (request == "Get LB") {
        auto leaderboard = db.getLeaderboardForEndless();

        for (const auto& entry : leaderboard)
        {
            data << entry.first << entry.second;  // username + score
        }

		return StatusInternetCode::SUCCESS_OK;

    }
	data << StatusInternetCode::NOT_FOUND;
	return StatusInternetCode::NOT_FOUND;
}

ServerDB::~ServerDB(){}
