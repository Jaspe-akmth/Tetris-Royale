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
    ScreenManager screenManager(window, serverDB, serverGameController, gameServer, currentUsername);
    ResourceManager::getInstance();


    while(window.isOpen()){
        sf::Event event;
        window.waitEvent(event); //a Blocking event handling
        if(event.type == sf::Event::Closed)
            window.close();
        screenManager.getCurrentScreen().handleEvent(event);
        // For the game we could check if it's the GameScreen then call pollEvent instead of waitEvent

        window.clear(sf::Color::Black);
        window.draw(screenManager.getCurrentScreen());
        window.display();
    }
};
