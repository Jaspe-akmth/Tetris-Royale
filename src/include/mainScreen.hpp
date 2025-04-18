#pragma once

#include "screen.hpp"
#include "screenManager.hpp"
#include "textButton.hpp"

class MainScreen:public Screen{
    public:
    MainScreen(ScreenManager* screenManager);
    void handleEvent(const sf::Event& event) override;
//    void update() override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};
