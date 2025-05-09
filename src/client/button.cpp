#include "../include/button.hpp"

// Constructor for Button: sets initial properties from a ButtonConfig object
Button::Button(const ButtonConfig& config){
    setPosition(config.position);   // Set button position
    setSize(config.size);           // Set button size
    setColor(config.color);         // Set button fill color
    setCallback(config.callback);   // Set callback function to execute on click
}

// Destructor for Button (no dynamic memory to release here)
Button::~Button(){}

// Draw the button shape to the given render target
void Button::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    target.draw(shape, states);
}

// Check if a given position (typically mouse) is hovering over the button
bool Button::hovering(sf::Vector2f pos){
    return shape.getGlobalBounds().contains(pos);
}

// Handle SFML events
void Button::handleEvent(const sf::Event& event){
    switch(event.type){
        case sf::Event::MouseButtonPressed: {
            // Get mouse position from the event
            sf::Vector2f mousePosition = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
            // If the mouse is over the button, execute the callback
            if(hovering(mousePosition)){
                callback();
            }
            break;
        }
        default:
            break;
    }
}

// Return the button's current position
sf::Vector2f Button::getPosition() const{
    return shape.getPosition();
}

// Return the button's width
int Button::getWidth() const{
    return getSize().x;
}

// Return the button's height
int Button::getHeight() const{
    return getSize().y;
}

// Return the button's size as a vector (width, height)
sf::Vector2f Button::getSize() const{
    return shape.getSize();
}

// Return the button's fill color
sf::Color Button::getColor() const{
    return shape.getFillColor();
}

// Return a copy of the internal shape (useful for custom drawing logic)
sf::RectangleShape Button::getShape(){
    return shape;
}

// Set the button's position
void Button::setPosition(const sf::Vector2f& newPosition){
    shape.setPosition(newPosition);
}

// Set the button's width
void Button::setWidth(const int& newWidth){
    sf::Vector2f newSize = getSize();
    newSize.x = newWidth;
    setSize(newSize);
}

// Set the button's height
void Button::setHeight(const int& newHeight){
    sf::Vector2f newSize = getSize();
    newSize.y = newHeight;
    setSize(newSize);
}

// Set the button's size
void Button::setSize(const sf::Vector2f& newSize){
    shape.setSize(newSize);
}

// Set the button's fill color
void Button::setColor(const sf::Color& newColor){
    shape.setFillColor(newColor);
}

// Set the button's click callback function
void Button::setCallback(const std::function<void()> newCallback){
    callback = newCallback;
}
