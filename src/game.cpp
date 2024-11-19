#include "game.hpp"



Game::Game(){};

Game::Game(Player host, int maxPlayers): maxPlayers(maxPlayers), gameId(countId++){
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

Game::~Game(){};

