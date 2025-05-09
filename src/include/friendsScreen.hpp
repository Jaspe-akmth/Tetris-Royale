#pragma once
#include "screenInclude.hpp"
#include "globalState.hpp"


class FriendsScreen: public Screen{
    private:
    std::vector<TextButton> buttonVector;
    public:
        FriendsScreen(ScreenManager* screenManager);
        ~FriendsScreen();
        void handleEvent(const sf::Event& event) override;
        //    void update() override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
