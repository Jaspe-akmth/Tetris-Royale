#pragma once
#include "screenInclude.hpp"

class FriendsScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector;
        sf::Font font;
    public:
        FriendsScreen(ScreenManager* screenManager);
        ~FriendsScreen();
        void handleEvent(const sf::Event& event) override;
        //    void update() override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
