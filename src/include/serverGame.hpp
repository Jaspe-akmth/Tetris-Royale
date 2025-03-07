#pragma once

#include "server.hpp"
#include "endlessGame.hpp"
#include "duelGame.hpp"
#include "classicGame.hpp"
#include "royaleCompetitionGame.hpp"
#include "game.hpp"
#include <memory>

class ServerGame: public Server{
	std::vector<std::string> playerName;
	std::vector<std::string> observerName;
	std::vector<std::shared_ptr<Game>> games;

	statusInternetCode handleRequest(std::string request, sf::Packet args, sf::Packet& data, int index) override;
	void getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores);
	public:
	ServerGame(int port, int nbPlayer, std::string typeGame);
	~ServerGame() override;
};
