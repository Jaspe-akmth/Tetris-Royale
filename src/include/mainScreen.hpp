#pragma once

#include "screen.hpp"
#include "textButton.hpp"

class MainScreen: public Screen{
    std::vector<TextButton> buttonVector;
    sf::Font font;
    public:
    MainScreen();
    ~MainScreen();

    void handleEvent(const sf::Event& event) override;
//    void update() override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
