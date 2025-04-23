#pragma once
#include "screen.hpp"
#include "screenManager.hpp"
#include "gameGui.hpp"

#include "textButton.hpp"

class GameModeScreen: public Screen{
    std::vector<TextButton> buttonVector;
    bool launchGame = false;

    public:
        GameModeScreen(ScreenManager* screenManager);
        ~GameModeScreen();

        void handleEvent(const sf::Event& event);
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
        void setLaunchGame(bool launch){launchGame = launch;};
        bool getLaunchGame(){return launchGame;};
    };
