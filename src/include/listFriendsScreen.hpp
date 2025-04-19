#pragma once
#include "screenInclude.hpp"


class ListFriendsScreen: public Screen{
    private:
    std::vector<TextButton> buttonVector;
    std::vector<sf::Text> friendsText;     
    public:
        ListFriendsScreen(ScreenManager* screenManager);
        ~ListFriendsScreen();
        void handleEvent(const sf::Event& event) override;
        //    void update() override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
