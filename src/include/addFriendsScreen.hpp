#pragma once
#include "screen.hpp"
#include "screenManager.hpp"

class AddFriendsScreen: public Screen{
    private:
    std::vector<TextButton> buttonVector;
    std::vector<InputBox> inputBoxVector; 
    public:
        AddFriendsScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, std::string& currentUsername);
        ~AddFriendsScreen();
        void handleEvent(const sf::Event& event) override;
        //    void update() override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
