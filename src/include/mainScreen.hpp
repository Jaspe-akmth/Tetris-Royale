#pragma once

#include "screen.hpp"
#include "screenManager.hpp"
#include "textButton.hpp"
#include "globalState.hpp"
#include <SFML/Network.hpp>

class MainScreen:public Screen{
    std::vector<TextButton> buttonVector;
    sf::Font font;
    public:
    MainScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& serverDB);
    ~MainScreen();

    void handleEvent(const sf::Event& event) override;
//    void update() override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
