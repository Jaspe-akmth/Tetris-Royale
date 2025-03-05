#include "../include/serverDB.hpp"

ServerDB::ServerDB():Server(DB_SERVER_PORT){
	Logger::reset("ServerDB");
}

statusInternetCode ServerDB::handleRequest(std::string request, sf::Packet args, std::vector<std::string>& data, int index){
	index++;// TEST to get rid of warning
	if (request == "New Account") {
		std::string username, password;	
		args >> username >> password;
		if (db.createUser(username, password))
			return statusInternetCode::SUCCESS_OK;
		else
			return statusInternetCode::NOT_FOUND;
	} 
	else if (request == "Get Account"){
		std::string username, password;	
		args >> username >> password;
		if (db.loginUser(username, password)){ 
			//usernames.push_back(username);
			return statusInternetCode::SUCCESS_OK;
		}
		else
			return statusInternetCode::NOT_FOUND;
	}
	else if (request == "New Friend") {
		std::string username1, username2;
		args >> username1 >> username2;
		if(db.addFriend(username1, username2))
			return statusInternetCode::SUCCESS_OK;
		else
			return statusInternetCode::NOT_FOUND;
	} 
	else if (request == "Del Friend") {
		std::string username1, username2;
		args >> username1 >> username2;
		if(db.removeFriend(username1, username2))
			return statusInternetCode::SUCCESS_OK;
		else
			return statusInternetCode::NOT_FOUND;
	} 
	else if (request == "Get Friends"){
		std::string username;
		args >> username;
		data = db.retrieveFriends(username); 
		return statusInternetCode::SUCCESS_OK;
	} 
	else if (request == "Get Chat") {
		//db.getMessages(std::forward<Args>(args)...); //TOCHECK
	} 
	else if (request == "Get LB") {
		//db.getLeaderboardForEndless(); //TOCHECK
	} 
	return statusInternetCode::NOT_FOUND;
}

ServerDB::~ServerDB(){}
