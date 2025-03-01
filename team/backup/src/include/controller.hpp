#pragma once
#include <string>
#include <vector>
#include <memory>


#include "Game.hpp"

class Controller{
	std::vector<std::shared_ptr<Game>> games; // Or template or std::variant
										  
	void handleDataFromNetwork(std::string data);
	void giveGameMove(std::string move, std::shared_ptr<Game> game);

	public:
	std::vector<Grid> getGrids() const;
}
