#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>

#include "../include/serverConst.hpp"
#include "../include/screenInclude.hpp"

#include <memory>

int main(){
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Tetris Royal 99");

    sf::TcpSocket serverDB, serverGameController;
    std::shared_ptr<Screen> currentScreen = std::make_shared<MainScreen>();
//    std::shared_ptr<Screen> currentScreen = std::make_shared<AccountScreen>();

    while(window.isOpen()){
        sf::Event event;
        window.waitEvent(event); //a Blocking event handling
        if(event.type == sf::Event::Closed)
            window.close();
        currentScreen->handleEvent(event);

        window.clear(sf::Color::Black);
        window.draw(*currentScreen);
        window.display();
    }
};
