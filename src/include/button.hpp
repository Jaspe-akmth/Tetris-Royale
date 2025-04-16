#pragma once
#include "SFML/Graphics.hpp"

struct ButtonConfig{
    sf::Vector2f position = sf::Vector2f(0.f, 0.f);
    sf::Vector2f size = sf::Vector2f(100.f, 100.f);
    sf::Color color = sf::Color::White;
};

class Button : public sf::Drawable{

    sf::RectangleShape shape;
    protected:
    sf::RectangleShape getShape();
    
    public:
    Button(const ButtonConfig& config);
    ~Button();

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    bool hovering(sf::Vector2f pos);

    //Getter
    sf::Vector2f getPosition() const;
    int getWidth() const;
    int getHeight() const;
    sf::Vector2f getSize() const;
    sf::Color getColor() const;

    //Setter
    virtual void setPosition(const sf::Vector2f& newPosition);
    void setWidth(const int& newWidth);
    void setHeight(const int& newHeight);
    void setSize(const sf::Vector2f& newSize);
    void setColor(const sf::Color& newColor);
};
