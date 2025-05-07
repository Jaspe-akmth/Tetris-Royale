#include "../include/button.hpp"

Button::Button(const ButtonConfig& config){
    setPosition(config.position);
    setSize(config.size);
    setColor(config.color);
    setCallback(config.callback);
}

Button::~Button(){}

void Button::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    target.draw(shape, states);
}

bool Button::hovering(sf::Vector2f pos){
    return shape.getGlobalBounds().contains(pos);
}

void Button::handleEvent(const sf::Event& event){
    switch(event.type){
        case sf::Event::MouseButtonPressed:
            {
                sf::Vector2f mousePosition = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);                                                                                    
                if(hovering(mousePosition)){
                    callback();
                }
            }
        default:
            break;
    }
}

//Getter
sf::Vector2f Button::getPosition() const{
    return shape.getPosition();
}

int Button::getWidth() const{
    return getSize().x;
}

int Button::getHeight() const{
    return getSize().y;
}

sf::Vector2f Button::getSize() const{
    return shape.getSize();
}

sf::Color Button::getColor() const{
    return shape.getFillColor();
}

sf::RectangleShape Button::getShape(){
    return shape;
}

//Setter
void Button::setPosition(const sf::Vector2f& newPosition){
    shape.setPosition(newPosition);
}

void Button::setWidth(const int& newWidth){
    sf::Vector2f newSize = getSize();
    newSize.x = newWidth;
    setSize(newSize);
}

void Button::setHeight(const int& newHeight){
    sf::Vector2f newSize = getSize();
    newSize.y = newHeight;
    setSize(newSize);
}

void Button::setSize(const sf::Vector2f& newSize){
    shape.setSize(newSize);
}

void Button::setColor(const sf::Color& newColor){
    shape.setFillColor(newColor);
}

void Button::setCallback(const std::function<void()> newCallback){
    callback = newCallback;
}
