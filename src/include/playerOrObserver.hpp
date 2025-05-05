#pragma once

#include "screenInclude.hpp"

class PlayerOrObserverScreen : public Screen {
private:
    std::vector<TextButton> buttonVector;
    bool isPlayer = false;

public:
    PlayerOrObserverScreen(ScreenManager* screenManager);
    ~PlayerOrObserverScreen();

    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};