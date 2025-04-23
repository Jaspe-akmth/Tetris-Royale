#pragma once
#include "screen.hpp"
#include "textButton.hpp"
#include "inputBox.hpp"
#include "screenManager.hpp"
#include "../include/endlessGame.hpp"
#include "../include/serverConst.hpp"
#include "../include/endlessGame.hpp"
#include "../include/serverConst.hpp"

#include <vector>
#include <string>


class AccountScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector; 
        std::vector<InputBox> inputBoxVector;
        sf::TcpSocket& serverDB;
        sf::TcpSocket& serverGameController;
        std::string& currentUsername;
        sf::Font font;

    public:
        AccountScreen(ScreenManager* screenManager, sf::TcpSocket& dbSocket, sf::TcpSocket& gameSocket, std::string& username);
        virtual ~AccountScreen();
        void handleEvent(const sf::Event& event);
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
