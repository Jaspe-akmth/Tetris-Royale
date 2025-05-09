#pragma once

#include "server.hpp"
#include "endlessGame.hpp"
#include "duelGame.hpp"
#include "classicGame.hpp"
#include "royaleCompetitionGame.hpp"
#include "game.hpp"
#include <memory>
#include <algorithm>
#include <typeinfo>
#include <string>

template<typename TypeGame>
class ServerGame: public Server{
	std::string typeGame;
	std::vector<std::string> playerName;
	std::vector<size_t> idOfPlayerTCP;
	std::vector<std::string> observerName;

	std::vector<TypeGame> games;
	size_t maxNbPlayer;
	bool gameLaunched = false;
	size_t indexFirstPlayerConnected = -1;

	StatusInternetCode handleRequest(std::string request, sf::Packet& args, sf::Packet& data, size_t index) override;
	void getGameData(std::vector<Grid>& grids, std::vector<int>& combos, std::vector<int>& scores);
	void disconnected(size_t index) override;
	void setIndexFirstPlayerConnected(size_t newIndexFirstPlayerConnected){ indexFirstPlayerConnected = newIndexFirstPlayerConnected;}
	size_t getIndexFirstPlayerConnected(){return indexFirstPlayerConnected;}
	StatusInternetCode launch(sf::Packet& data, size_t index);
	void setTypeGame(std::string newTypeGame){typeGame = newTypeGame;} 
	std::string getTypeGame(){return typeGame;}
	int getWinningPlayerId();

	public:
	ServerGame(int port, size_t nbPlayer, std::string typeGame);
	~ServerGame() override;
};

template class ServerGame<RoyalCompetitionGame>;
template class ServerGame<ClassicGame>;
template class ServerGame<DuelGame>;
template class ServerGame<EndlessGame>;
