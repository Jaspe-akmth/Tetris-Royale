#pragma once
#include "SFML/Graphics.hpp"

class ScreenManager;

class Screen: public sf::Drawable{
    private:
        std::vector<TextButton> buttonVector;
        sf::Font font;
        ScreenManager* screenManager;
    public:
        Screen(ScreenManager* screenManager): screenManager{screenManager}{} 
        ~Screen();
        virtual void handleEvent(const sf::Event& event) = 0;
        virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override=0;
        std::vector<TextButton>& getButtonVector(){
            return buttonVector;
        }
        std::vector<TextButton> getButtonVectorWithoutReference() const{
            return buttonVector;
        }
        sf::Font& getFont(){
            return font;
        }
        ScreenManager* getScreenManager(){
            return screenManager;
        }
        //        virtual void update() = 0;
};
