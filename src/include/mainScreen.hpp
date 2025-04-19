#pragma once

#include "screenManager.hpp"

class ScreenManager;

class MainScreen:public Screen{
    public:
    MainScreen(ScreenManager* screenManager);
    ~MainScreen();
    void handleEvent(const sf::Event& event) override;
//    void update() override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};
