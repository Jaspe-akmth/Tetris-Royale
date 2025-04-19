#pragma once
#include "screen.hpp"
#include "screenManager.hpp"

#include "textButton.hpp"

class GameModeScreen: public Screen{
    std::vector<TextButton> buttonVector;
    public:
        GameModeScreen(ScreenManager* screenManager);
        ~GameModeScreen();

        void handleEvent(const sf::Event& event);
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
