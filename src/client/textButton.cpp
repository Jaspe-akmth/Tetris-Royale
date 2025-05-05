#include "../include/textButton.hpp"

TextButton::TextButton(const TextButtonConfig& config): Button(config.baseConfig){
    text.setFont(*config.font);
    setString(config.string);
    setStringColor(config.stringColor);
}

TextButton::~TextButton(){};

void TextButton::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    Button::draw(target, states);
    target.draw(text, states);
}

void TextButton::updateStringPosition() {
    sf::FloatRect buttonBounds = getShape().getGlobalBounds();
    sf::FloatRect textBounds = text.getLocalBounds();

    // Correction : centrage visuel exact
    text.setOrigin(
            textBounds.left + textBounds.width / 2.f,
            textBounds.top + textBounds.height / 2.f
    );

    text.setPosition(
            buttonBounds.left + buttonBounds.width / 2.f,
            buttonBounds.top + buttonBounds.height / 2.f
    );
}


std::string TextButton::getString() const{
    return text.getString();
}

sf::Color TextButton::getStringColor() const{
    return text.getFillColor();
}

Alignment TextButton::getAlignment() const{
    return alignment;
}

void TextButton::setFontSize(int fontSize) {
    text.setCharacterSize(fontSize);
}

void TextButton::setString(const std::string& newString){
    text.setString(newString);
    updateStringPosition();
}

void TextButton::setStringColor(const sf::Color& newColor){
    text.setFillColor(newColor);
}

void TextButton::setPosition(const sf::Vector2f& newPosition){
    Button::setPosition(newPosition);
    updateStringPosition();
}

void TextButton::setAlignment(const Alignment& newAlignment){
    alignment = newAlignment;
}

