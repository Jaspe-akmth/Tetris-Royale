#pragma once
#include <SFML/Graphics.hpp>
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
    bool isConfidential = false;
};


//Should inherits from Box(not implemented now) so no duplicate between here && Button TODO
class InputBox:public sf::Drawable{
private:
    sf::RectangleShape shape;
    sf::Text text;//For Display
    sf::Text placeholderText;
    bool focused;
    bool isConfidential;
    std::string currentInput; //For Logic

public:
    InputBox(InputBoxConfig config);
    ~InputBox();

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    bool hovering(sf::Vector2f mousePos) const;
    void handleEvent(const sf::Event& event);

    void setFontSize(int fontSize);

    void setColor(const sf::Color& color);

    void addChar(char charToAdd);
    void removeLastChar();
    void clear();

    std::string getString() const;
    bool getFocused() const;

    void setString(std::string newString);
    void setIsFocused(bool newFocused);
    void setIsConfidential(bool value);
};

