#pragma once

#include "screen.hpp"
#include "screenManager.hpp"
#include "textButton.hpp"

#include <SFML/Graphics.hpp>

#include <iostream>

class GameMenuScreen : public Screen {
    std::vector<TextButton> buttonVector;
    public:
        GameMenuScreen(ScreenManager* screenManager);
        ~GameMenuScreen();

        void handleEvent(const sf::Event& event) override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
