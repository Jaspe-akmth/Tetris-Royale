#pragma once
#include "SFML/Graphics.hpp"
#include "textButton.hpp"



class Screen: public sf::Drawable{
    private:
        std::vector<TextButton> buttonVector;
        sf::Font font;
    public:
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
        //        virtual void update() = 0;
};
