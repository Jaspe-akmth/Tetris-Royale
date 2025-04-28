#pragma once
#include "textButton.hpp"
#include "inputBox.hpp"
#include "screenManager.hpp"
#include "endlessGame.hpp"
#include "serverConst.hpp"
#include "SFML/Network.hpp"

#include <vector>
#include <string>



class AccountScreen: public Screen{
private:
    std::vector<TextButton> buttonVector;
    std::vector<InputBox> inputBoxVector;

public:
    AccountScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, sf::TcpSocket& serverGameController, std::string& currentUsername);
    virtual ~AccountScreen();
    void handleEvent(const sf::Event& event);
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

