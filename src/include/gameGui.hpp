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

const int CELL_SIZE = 50;

class GameGuiScreen: public Screen {
private:
    sf::RenderTarget& target;
    sf::RenderStates states;
    sf::TcpSocket* gameServer = nullptr;
    
    int idPlayer;
    int nbPlayer;
    bool isPlayer;

    sf::RenderWindow* window = dynamic_cast<sf::RenderWindow*>(&target);
    const sf::Font& font = ResourceManager::getInstance().getFont("default");
    sf::Music backgroundMusic;
public:
    GameGuiScreen(sf::RenderWindow& target,const sf::RenderStates states);
    ~GameGuiScreen();

    void handleEvent(const sf::Event& event) override{
        //handleEvent
    };
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override{
        //draw
    };

    void drawRedTriangle(sf::RenderWindow& window, sf::Vector2f position, const std::string& direction) ;
    void drawGrid(sf::RenderTarget& target, sf::RenderStates states, const Grid& grid,sf::Vector2f origin);
    void drawGrids(std::vector<Grid> grids);
    void drawHUD(sf::RenderTarget& target, sf::RenderStates states, std::vector<int> scores, std::vector<int> combos);
    void drawGameOver();
    void startGame() override;
    void sendInputToServer(char input);
    sf::Color getColor(const std::string& color);
    void applyBonusInvertedControls(sf::RenderWindow& window ,sf::Vector2f playerOrigin, char pressedKey) ;
    void applyBonusLightning(Grid& grid, sf::RenderWindow& window);
    void applyMalusPushLines(Grid& grid, sf::RenderWindow& window) ;
    void render(bool& isWindowOpen, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) ;
    void displayStatusPanel(sf::RenderWindow& window, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) ;
    void setGameServer(sf::TcpSocket* newGameServer) override{
        gameServer = newGameServer;
    }
    void setIdPlayer(int newIdPlayer) override{
        idPlayer = newIdPlayer;
    }
};
