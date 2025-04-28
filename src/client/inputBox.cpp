#include "../include/inputBox.hpp"

InputBox::InputBox(InputBoxConfig config): focused(false){
    shape.setPosition(config.position);
    shape.setSize(config.size);
    shape.setFillColor(config.color);

    text.setPosition(config.position.x, config.position.y);
    setString(config.string);
    text.setFont(*config.font);
    text.setFillColor(config.stringColor);

    isConfidential = config.isConfidential;

    placeholderText.setFont(*config.font);
    placeholderText.setFillColor(sf::Color(150, 150, 150));
//    placeholderText.setCharacterSize(20);
    placeholderText.setString(config.placeholder);
    placeholderText.setPosition(config.position);

}

InputBox::~InputBox(){}

void InputBox::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(shape, states);
    if (text.getString().isEmpty()) {
        target.draw(placeholderText, states);
    } else {
        target.draw(text, states);
    }
}

bool InputBox::hovering(sf::Vector2f mousePos) const{
    return shape.getGlobalBounds().contains(mousePos);
}

void InputBox::handleEvent(const sf::Event& event){
    switch(event.type){
    case sf::Event::MouseButtonPressed:
        {
            sf::Vector2f mousePosition = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
            if(hovering(mousePosition)){
                setIsFocused(true);  // Set focus on this input box
            }
            else{
                if (focused) {
                    setIsFocused(false);  // Unfocus if click is outside the box
                }
            }
            break;
        }

    case sf::Event::TextEntered:
        if (getFocused()) {
            if (event.text.unicode == '\b') { // Backspace
                removeLastChar();  // Remove character if backspace is pressed
            } else if (event.text.unicode != '\r' && event.text.unicode != '\n') { // Ignore Enter keys
                addChar(static_cast<char>(event.text.unicode));  // Add characters if focused
            }
        }
        break;
    }
}


void InputBox::addChar(char charToAdd){
    if (std::isprint(static_cast<unsigned char>(charToAdd))){
        currentInput += charToAdd;
        text.setString(currentInput);
    }
}

void InputBox::removeLastChar() {
    if (!currentInput.empty()){
        currentInput.pop_back();
        text.setString(currentInput);
    }
}

void InputBox::clear() {
  text.setString("");
}

void InputBox::setFontSize(int fontSize) {
    text.setCharacterSize(fontSize);
    placeholderText.setCharacterSize(fontSize);
}

std::string InputBox::getString() const{
    return currentInput;
}

bool InputBox::getFocused() const{
    return focused;
}

void InputBox::setString(std::string newString){
    if(!isConfidential)
        text.setString(newString);
    else
        text.setString(std::string('*', newString.length()));
}

void InputBox::setIsFocused(bool newFocused){
    focused = newFocused;

    if(newFocused)
        shape.setFillColor(sf::Color::Yellow);
    else
        shape.setFillColor(sf::Color::White);
}

void InputBox::setIsConfidential(bool value) {
    isConfidential = value;
}
