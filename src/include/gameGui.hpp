#pragma once

#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>
#include "serverConst.hpp"
#include "gameConst.hpp"
#include "resourceManager.hpp"
#include <unordered_map>
#include "grid.hpp"

class GameGui {
private:
    sf::RenderTarget& target;
    sf::RenderStates states;
    sf::TcpSocket& gameServer;
    
    int idPlayer;
    int nbPlayer;
    bool isPlayer;
    TypeGameId typeGame;
    //std::vector<Grid>& grids;
    int cellSize = 50;
public:
    GameGui(sf::TcpSocket& gameServer, sf::RenderTarget& target,sf::RenderStates states);
    ~GameGui();


    void drawGrid(sf::RenderTarget& target, sf::RenderStates states, const Grid& grid,sf::Vector2f origin);
    void startGame();
    sf::Color getColor(const std::string& color);
    void applyBonusInvertedControls(sf::RenderWindow& window) ;
    void applyBonusLightning(Grid& grid, sf::RenderWindow& window);
    void applyMalusPushLines(Grid& grid, sf::RenderWindow& window) ;
    void render(bool& isWindowOpen, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) ;
    void displayStatusPanel(const std::string& currentBonus, const std::string& currentMalus, int effectDuration) ;
};
