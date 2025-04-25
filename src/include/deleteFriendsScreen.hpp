#pragma once
#include "screen.hpp"
#include "screenManager.hpp"


class DeleteFriendsScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector;
        std::vector<InputBox> inputBoxVector; 
    public:
        DeleteFriendsScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, std::string& currentUsername);
        ~DeleteFriendsScreen();
        void handleEvent(const sf::Event& event) override;
        //    void update() override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
