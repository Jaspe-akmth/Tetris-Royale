#pragma once

#include "server.hpp"
#include "endlessGame.hpp"
#include "duelGame.hpp"
#include "classicGame.hpp"
#include "royaleCompetitionGame.hpp"
#include "game.hpp"
#include <memory>
#include <algorithm>

template<typename TypeGame>
class ServerGame: public Server{
	std::vector<std::string> playerName;
	std::vector<size_t> idOfPlayerTCP;
	std::vector<std::string> observerName;
	std::vector<TypeGame> games;
	size_t maxNbPlayer;
	bool gameLaunched = false;

	statusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) override;
	void getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores);
	void disconnected(int index) override;
	public:
	ServerGame(int port, size_t nbPlayer);
	~ServerGame() override;
};

template class ServerGame<RoyalCompetitionGame>;
template class ServerGame<ClassicGame>;
template class ServerGame<DuelGame>;
template class ServerGame<EndlessGame>;
