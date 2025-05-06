#pragma once
#include "screen.hpp"
#include "screenManager.hpp"
//#include "gameGui.hpp"

#include "textButton.hpp"
#include "inputBox.hpp"

class GameModeScreen: public Screen{
    std::vector<TextButton> buttonVector;
    std::vector<InputBox> inputBoxVector;
    
    bool launchGame = false;
    bool isPlayer = true;
    int maxPlayers = 0;
    void launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet, ScreenManager* ScreenManager, std::string& currentUsername);
    public:
        GameModeScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, std::string& currentUsername);
        ~GameModeScreen();

        void handleEvent(const sf::Event& event);
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

        void maxPlayersToInt();
        void setMaxPlayers(int maxPlayers){this->maxPlayers = maxPlayers;};
        
        void setLaunchGame(bool launch){launchGame = launch;};
        bool getLaunchGame(){return launchGame;};
    };

