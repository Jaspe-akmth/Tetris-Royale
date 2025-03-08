#pragma once

#include "server.hpp"
#include "endlessGame.hpp"
#include "duelGame.hpp"
#include "classicGame.hpp"
#include "royaleCompetitionGame.hpp"
#include "game.hpp"
#include <memory>

template<typename GameType>
class ServerGame: public Server{
	std::vector<std::string> playerName;
	std::vector<std::string> observerName;
	std::vector<GameType> games;

	statusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) override;
	void getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores);
	public:
	ServerGame(int port, int nbPlayer);
	~ServerGame() override;
};

template class ServerGame<RoyalCompetitionGame>;
template class ServerGame<ClassicGame>;
template class ServerGame<DuelGame>;
template class ServerGame<EndlessGame>;
