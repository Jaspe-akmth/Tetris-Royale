#pragma once
#include "screen.hpp"
#include "textButton.hpp"

#include <vector>
#include <string>


class AccountScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector; 
        sf::Font font;
     
    public:
        AccountScreen();
        virtual ~AccountScreen();

        void handleEvent(const sf::Event& event);
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
