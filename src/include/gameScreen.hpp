#pragma once

#include "screen.hpp"
#include <SFML/Graphics.hpp>

class GameScreen : public Screen {
    sf::Font font;
    sf::Text message;
    public:
        GameScreen(ScreenManager* screenManager);
        ~GameScreen();

        void handleEvent(const sf::Event& event) override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};