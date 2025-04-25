#pragma once
#include "textButton.hpp"
#include "inputBox.hpp"
#include "screenManager.hpp"
#include "../include/endlessGame.hpp"
#include "../include/serverConst.hpp"

#include "SFML/Network.hpp"
#include "serverConst.hpp"

#include <vector>
#include <string>
#include <iostream>



class AccountScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector; 
        std::vector<InputBox> inputBoxVector;

    public:
        AccountScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, sf::TcpSocket& serverGameController);
        virtual ~AccountScreen();
        void handleEvent(const sf::Event& event);
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
