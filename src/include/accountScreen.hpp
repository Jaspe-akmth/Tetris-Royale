#pragma once
#include "inputBox.hpp"
#include "screenManager.hpp"

#include <vector>
#include <string>

class ScreenManager;

class AccountScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector; 
        std::vector<InputBox> inputBoxVector;
        
        sf::Font font;

    public:
        AccountScreen(ScreenManager* screenManager);
        virtual ~AccountScreen();

        void handleEvent(const sf::Event& event);
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
