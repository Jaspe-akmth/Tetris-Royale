#include "../include/serverDB.hpp"

ServerDB::ServerDB():Server(DB_SERVER_PORT){
	addLogs("### ServerDB ###");
}

statusInternetCode ServerDB::handleRequest(std::string request, sf::Packet args, sf::Packet& data, int index, sf::TcpSocket* clientSocket){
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
		if (db.loginUser(username, password)){ 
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
		if(db.addFriend(username1, username2)){
			data << statusInternetCode::SUCCESS_OK;
			return statusInternetCode::SUCCESS_OK;
		}
		else{
			data << statusInternetCode::NOT_FOUND;
			return statusInternetCode::NOT_FOUND;
		}
	} 
	else if (request == "Del Friend") {
		std::string username1, username2;
		args >> username1 >> username2;
		if(db.removeFriend(username1, username2)){
			data << statusInternetCode::SUCCESS_OK;
			return statusInternetCode::SUCCESS_OK;
		}
		else{
			data << statusInternetCode::NOT_FOUND;
			return statusInternetCode::NOT_FOUND;
		}
	} 
	else if (request == "Get Friends"){
		std::string username;
		args >> username;
		std::vector<std::string> friendsList = db.retrieveFriends(username);
		data << statusInternetCode::SUCCESS_OK;
		for(std::string friends:friendsList)	
			data << friends;
		return statusInternetCode::SUCCESS_OK;
	} 
	else if (request == "Get Chat") {
		//db.getMessages(std::forward<Args>(args)...); //TOCHECK
	} 
	else if (request == "Get LB") {
        auto leaderboard = db.getLeaderboardForEndless();

        sf::Packet responsePacket;
        for (const auto& entry : leaderboard)
        {
            responsePacket << entry.first << entry.second;  // username + score
        }

        if (clientSocket->send(responsePacket) != sf::Socket::Done)
        {
            std::cerr << "Failed to send leaderboard to client.\n";
        }
		return statusInternetCode::SUCCESS_OK;

    }
	data << statusInternetCode::NOT_FOUND;
	return statusInternetCode::NOT_FOUND;
}

ServerDB::~ServerDB(){}
