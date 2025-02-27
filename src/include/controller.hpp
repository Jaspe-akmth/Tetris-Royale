#pragma once
#include <string>
#include <vector>
#include <memory>


#include "Game.hpp"

class Controller{
	std::vector<std::shared_ptr<Game>> games; // Or template or std::variant
										  
	void handleDataFromServer(std::string data);
	void giveGameMove(int move, std::shared_ptr<Game> game);

	public:
	std::vector<Grid> getGrids() const;
};
