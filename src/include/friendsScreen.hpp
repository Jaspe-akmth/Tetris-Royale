#pragma once

#include "screenManager.hpp"

class ScreenManager;

class FriendsScreen: public Screen{
    private:

    public:
    FriendsScreen(ScreenManager* screenManager);
    ~FriendsScreen();
    void handleEvent(const sf::Event& event) override;
//    void update() override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};