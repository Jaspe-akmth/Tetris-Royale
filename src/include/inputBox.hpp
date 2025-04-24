#pragma once
#include "SFML/Graphics.hpp"
#include "resourceManager.hpp"
#include <string>


struct InputBoxConfig{
    sf::Vector2f position = sf::Vector2f(0.f,0.f);
    sf::Vector2f size = sf::Vector2f(100.f,100.f);
    sf::Color color = sf::Color::White;
    std::string placeholder = "Write...";
    const sf::Font* font = &ResourceManager::getInstance().getFont("default");
    sf::Color stringColor = sf::Color::Black;
    std::string string = "";
};


//Should inherits from Box(not implemented now) so no duplicate between here && Button TODO
class InputBox:public sf::Drawable{
    private:
        sf::RectangleShape shape;
        sf::Text text;
        sf::Text placeholderText;
        bool focused;
        bool isPassword = false;
        std::string passwordText;


public:
        InputBox(InputBoxConfig config);
        ~InputBox();

        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
        bool hovering(sf::Vector2f mousePos) const;
        void handleEvent(const sf::Event& event);

        void addChar(char charToAdd);
        void removeLastChar();

        std::string getString() const;
        bool getFocused() const;

        void setString(std::string newString);
        void setIsFocused(bool newFocused);

        void setIsPassword(bool value);
        std::string getPassword() const;
        void addPasswordChar(char charToAdd);
        void removePasswordChar();
};
