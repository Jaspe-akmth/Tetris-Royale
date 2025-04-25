#pragma once
#include "screen.hpp"
#include "screenManager.hpp"
#include "gameGui.hpp"

#include "textButton.hpp"
#include "inputBox.hpp"

class GameModeScreen: public Screen{
    std::vector<TextButton> buttonVector;
    bool launchGame = false;
    std::vector<InputBox> inputBoxVector;
    void launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet);
    public:
        GameModeScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer);
        ~GameModeScreen();

        void handleEvent(const sf::Event& event);
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

        void setLaunchGame(bool launch){launchGame = launch;};
        bool getLaunchGame(){return launchGame;};
    };

