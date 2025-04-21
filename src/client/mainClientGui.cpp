#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>

#include "../include/serverConst.hpp"
#include "../include/screenInclude.hpp"
#include "../include/screenManager.hpp"
#include "../include/resourceManager.hpp"

#include <memory>

int main(){
    std::string currentUsername;

    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Tetris Royal 99");


    sf::TcpSocket serverDB, serverGameController, gameServer;
    sf::Packet packet;
    ScreenManager screenManager(window, serverDB, serverGameController, gameServer, currentUsername); // <- AJOUT gameServer ici

    ResourceManager::getInstance();

    
    
    while (window.isOpen()) {
        sf::Event event;
        GameModeScreen* gameModeScreen = dynamic_cast<GameModeScreen*>(&screenManager.getCurrentScreen());
        if (gameModeScreen && gameModeScreen->getLaunchGame()) {
            // En jeu : utiliser pollEvent dans startGame()   
            GameGui gameGui(gameServer, window, sf::RenderStates::Default);
            gameGui.startGame();
            gameModeScreen->setLaunchGame(false);
            screenManager.setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
        } else {
            // Hors jeu : utiliser waitEvent
            window.waitEvent(event);
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            screenManager.getCurrentScreen().handleEvent(event);
        }
    
        window.clear(sf::Color::Black);
        window.draw(screenManager.getCurrentScreen());
        window.display();
    }
};
