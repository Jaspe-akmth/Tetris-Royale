#include "../include/inputBox.hpp"

InputBox::InputBox(InputBoxConfig config): focused(false){
    shape.setPosition(config.position);
    shape.setSize(config.size);
    shape.setFillColor(config.color);
    text.setPosition(config.position.x, config.position.y);
    setString(config.string);
    text.setFont(*config.font);
    text.setFillColor(config.stringColor);

    placeholderText.setFont(*config.font);
    placeholderText.setFillColor(sf::Color(150, 150, 150));
    placeholderText.setCharacterSize(20);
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
                setIsFocused(true);
            }
            else{
                setIsFocused(false);
            }
            break;
        }
        case sf::Event::TextEntered:
            if (getFocused()) {
                if (event.text.unicode == '\b') {
                    if (isPassword) {
                        removePasswordChar();
                    } else {
                        removeLastChar();
                    }
                } else {
                    if (isPassword) {
                        addPasswordChar(static_cast<char>(event.text.unicode));
                    } else {
                        addChar(static_cast<char>(event.text.unicode));
                    }
                }
            }
            break;
    }
}

void InputBox::addChar(char charToAdd){
    if (std::isprint(static_cast<unsigned char>(charToAdd))){
        std::string current = text.getString();
        current += charToAdd;
        text.setString(current);
    }
}

void InputBox::removeLastChar() {
    std::string current = text.getString();
    if (!current.empty()) {
        current.pop_back();
        text.setString(current);
    }
}

void InputBox::clear() {
    if (isPassword) {
        passwordText.clear();
        text.setString("");
    } else {
        text.setString("");
    }
}

void InputBox::setFontSize(int fontSize) {
    text.setCharacterSize(fontSize);
    placeholderText.setCharacterSize(fontSize);
}

std::string InputBox::getString() const{
    return text.getString().toAnsiString();
}

bool InputBox::getFocused() const{
    return focused;
}

void InputBox::setString(std::string newString){
    text.setString(newString);
}

void InputBox::setIsFocused(bool newFocused){
    focused = newFocused;

    if(newFocused)
        shape.setFillColor(sf::Color::Yellow);
    else
        shape.setFillColor(sf::Color::White);
}

void InputBox::setIsPassword(bool value) {
    isPassword = value;
}

std::string InputBox::getPassword() const {
    return passwordText;
}

void InputBox::addPasswordChar(char charToAdd) {
    if (std::isprint(static_cast<unsigned char>(charToAdd))) {
        passwordText += charToAdd;
        text.setString(std::string(passwordText.length(), '*'));
    }
}

void InputBox::removePasswordChar() {
    if (!passwordText.empty()) {
        passwordText.pop_back();
        text.setString(std::string(passwordText.length(), '*'));
    }
}
