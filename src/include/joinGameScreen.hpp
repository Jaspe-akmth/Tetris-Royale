#pragma once
#include "screenInclude.hpp"

class JoinGameScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector;
        std::vector<InputBox> inputBoxVector;
        bool isPlayer = false;
    public:
        JoinGameScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& serverGame, std::string& currentUsername);
        ~JoinGameScreen();

        void setIsPlayer(bool value) { isPlayer = value;}
        void draw(sf::RenderTarget& target, sf::RenderStates states) const;
        void handleEvent(const sf::Event& event);
        void launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet, ScreenManager* screenManager, bool isPlayer, std::string& currentUsername);
};