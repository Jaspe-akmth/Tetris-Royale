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
		ChatManager chatManager;
		std::vector<std::shared_ptr<Game>> games; // Or template or std::variant
											
		void handleDataFromServer(std::string data);
		void giveGameMove(int move, std::shared_ptr<Game> game);
		template <typename... Args>
		int choiceServices(std::string choice, Args&&... args);
		template<typename T>
		void addGame();
		void startGame();

	public:
	std::vector<Grid> getGrids() const;
};
