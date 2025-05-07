#pragma once

#include <iostream>
#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>
#include "serverConst.hpp"
#include "gameConst.hpp"
#include "resourceManager.hpp"
#include <unordered_map>
#include "grid.hpp"

class GameGui {
private:
    sf::TcpSocket& gameServer;
    sf::RenderTarget& target;
    sf::TcpSocket& serverDB;
    std::string& currentUsername;
    sf::TcpSocket& serverGameController;    
    sf::RenderStates states;   

    // int idPlayer;
    // int nbPlayer;
    // bool isPlayer;
    std::vector<Grid> grids;
    std::vector<int> scores, combos;

    int cellSize = 50;
    sf::RenderWindow* window = dynamic_cast<sf::RenderWindow*>(&target);
    const sf::Font& font = ResourceManager::getInstance().getFont("default");
    sf::Music backgroundMusic;
public:
    GameGui(sf::TcpSocket& gameServer, sf::RenderTarget& target, sf::TcpSocket& serverDB, std::string& currentUsername, sf::TcpSocket& serverGameController, sf::RenderStates states);
    ~GameGui();

    void drawRedTriangle(sf::RenderWindow& window, sf::Vector2f position, const std::string& direction) ;
    void drawGrid(sf::RenderTarget& target, sf::RenderStates states, const Grid& grid,sf::Vector2f origin);
    void drawGrids(std::vector<Grid> grids);
    void drawHUD(sf::RenderTarget& target, sf::RenderStates states, std::vector<int> scores, std::vector<int> combos);
    void drawGameOver();
    void startGame();
    void sendInputToServer(char input, bool& isFinished);
    sf::Color getColor(const std::string& color);
    void applyBonusInvertedControls(sf::RenderWindow& window ,sf::Vector2f playerOrigin, char pressedKey) ;
    void applyBonusLightning(Grid& grid, sf::RenderWindow& window);
    void applyMalusPushLines(Grid& grid, sf::RenderWindow& window) ;
    void render(bool& isWindowOpen, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) ;
    void displayStatusPanel(sf::RenderWindow& renderWindow, const std::string& currentBonus, const std::string& currentMalus, int effectDuration);
    };
