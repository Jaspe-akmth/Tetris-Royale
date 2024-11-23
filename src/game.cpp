#include "game.hpp"
using namespace std;

int Game::countId = 0;

Game::Game(): gameId(countId++), maxPlayers(0){};

Game::Game(Player host, int maxPlayers):gameId(countId++), maxPlayers(maxPlayers){
    players.push_back(host);
    state = "matchmaking";
    createGrid();
};

void Game::startParty(){
    state = "ongoing";
};

void Game::createGrid(){
    // Grid();
};

Player Game::getPlayer(int playerIndex){
    return players[playerIndex];
}

void Game::addPlayer(Player player){
    if(players.size() < maxPlayers)
        players.push_back(player);
}


Game::~Game(){};

