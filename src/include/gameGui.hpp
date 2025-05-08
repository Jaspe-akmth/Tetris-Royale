#pragma once

#include <iostream>
#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>
#include "serverConst.hpp"
#include "gameConst.hpp"
#include "resourceManager.hpp"
#include <unordered_map>
#include "grid.hpp"
#include "screen.hpp"

const int CELL_SIZE = 40;

class GameGui{
private:
    sf::TcpSocket& gameServer;
    sf::RenderTarget& target;
    sf::TcpSocket& serverDB;
    std::string& currentUsername;
    sf::TcpSocket& serverGameController;    
    sf::RenderStates states;   
    TypeGameId gameType;


    int idPlayer;
    int nbPlayer;
    bool isPlayer;
    int targetedEnemyId = 1;
    bool isSelectingTarget = false;
    sf::Clock blinkClock; // Pour faire clignoter le contour


    std::vector<Grid> grids;
    std::vector<int> scores, combos;


    sf::RenderWindow* window = dynamic_cast<sf::RenderWindow*>(&target);
    const sf::Font& font = ResourceManager::getInstance().getFont("default");
    sf::Music backgroundMusic;
public:
    GameGui(sf::TcpSocket& gameServer, sf::RenderTarget& target, sf::TcpSocket& serverDB, std::string& currentUsername, sf::TcpSocket& serverGameController, sf::RenderStates states, int idPlayer,TypeGameId gameType);
    ~GameGui();
    void drawWinner();
    void drawRedTriangle(sf::RenderWindow& window, sf::Vector2f position, const std::string& direction) ;
    void drawGrid(sf::RenderTarget& target, sf::RenderStates states, const Grid& grid,sf::Vector2f origin);
    void drawGrids(std::vector<Grid> grids);
    void drawHUD(std::vector<int> scores, std::vector<int> combos);
    void drawGameOver();
    void startGame();
    bool handleVictory();
    void sendInputToServer(char input, bool& isFinished);
    sf::Color getColor(const std::string& color);
    void applyBonusInvertedControls(sf::RenderWindow& window ,sf::Vector2f playerOrigin, char pressedKey) ;
    void applyBonusLightning(Grid& grid, sf::RenderWindow& window);
    void applyMalusPushLines(Grid& grid, sf::RenderWindow& window) ;
    void render(bool& isWindowOpen, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) ;
    void displayStatusPanel(sf::RenderWindow& window, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) ;
    void startTargetSelection();         // Active le mode sélection
    void stopTargetSelection();          // Désactive le mode sélection
    bool isTargetSelectionActive() const;
    void selectNextTarget(int totalPlayers); // Pour changer la cible
    // int getTargetedEnemy() const;

    TypeGameId getGameType() const {
        return gameType;
    }

    void setGameType(TypeGameId newGameType) {
        gameType = newGameType;
    }
    void setTargetedEnemy(int enemyId) {
        targetedEnemyId = enemyId;
    }
    int getTargetedEnemy() const {
        return targetedEnemyId;
    }
    
    // void sendPowerToServer(Power power, int targetedPlayer) {
    //     sf::Packet packet;
    //     packet << "Execute Power";
    //     packet << targetedEnemyId << Power::INVERT_CTRL;
    //     gameServer.send(packet);

    //     std::cout << "Sending power: " << static_cast<int>(power) << " to player: " << targetedPlayer << std::endl;
    // }
    
};
