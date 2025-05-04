#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>

class ScreenManager;

class Screen: public sf::Drawable{
    public:
        Screen();
        virtual ~Screen();

        virtual void handleEvent(const sf::Event& event) = 0;
        virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override=0;
        //        virtual void update() = 0;
        virtual void setGameServer(sf::TcpSocket* newGameServer){}
        virtual void setIdPlayer(int newIdPlayer){}
        virtual void startGame(){}
};
