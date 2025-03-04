#pragma once
#include <string>
#include <vector>
#include <memory>

#include "chatManager.hpp"
#include "bdd.hpp"
#include "game.hpp"

class Controller{
	private:
		enum statusCode {
			OKAY = 200,
			NOT_FOUND = 404
		};
		DatabaseManager db = DatabaseManager("database_name");
		//ChatManager chatManager(db, );
		std::vector<std::shared_ptr<Game>> games; // Or template or std::variant
		std::vector<std::string> usernames;	
		std::vector<std::string> matchmaking;
		std::vector<int> idMatchmaking;							
		void handleDataFromServer(std::string data);
		void giveGameMove(int move, std::shared_ptr<Game> game);
		template<typename T>
		void addGame();
		void startGame();

	public:
		Controller();
		~Controller();
		std::vector<Grid> getGrids() const;
		int choiceServices(std::string choice, sf::Packet args, std::vector<std::string>& data, int index, std::vector<int>& newIdMatchmaking, std::vector<Grid>& gridsOfGames);	
};
