#pragma once
#include "screenInclude.hpp"


class AddFriendsScreen: public Screen{
    private:
    std::vector<TextButton> buttonVector;
    std::vector<InputBox> inputBoxVector; 
    public:
        AddFriendsScreen(ScreenManager* screenManager);
        ~AddFriendsScreen();
        void handleEvent(const sf::Event& event) override;
        //    void update() override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
