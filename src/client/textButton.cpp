#include "../include/textButton.hpp"

//void TextButton::showTemporaryMessage(sf::RenderWindow& window, const std::string& message, const sf::Font& font, sf::Color color, int durationMs) {
//    sf::Text text;
//    text.setFont(font);
//    text.setString(message);
//    text.setCharacterSize(40);
//    text.setFillColor(sf::Color::Red);
//
//    sf::FloatRect textBounds = text.getLocalBounds();
//    text.setOrigin(textBounds.width / 2, textBounds.height / 2);
//    text.setPosition(window.getSize().x / 2.f, window.getSize().y / 4.f);
//
//    window.clear();
//    window.draw(text);
//    window.display();
//
//    std::this_thread::sleep_for(std::chrono::milliseconds(durationMs));
//}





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

void TextButton::updateStringPosition(){
    sf::FloatRect buttonBounds = getShape().getGlobalBounds();
    sf::FloatRect textBounds = text.getLocalBounds();

    float textX = buttonBounds.left;
    float textY = buttonBounds.top;

    switch (alignment){
        case Alignment::Center:
            textX = buttonBounds.left + (buttonBounds.width - textBounds.width) / 2.f;
            textY = buttonBounds.top + (buttonBounds.height - textBounds.height) / 2.f;
            break;
        case Alignment::Left:
            textY = buttonBounds.top + (buttonBounds.height - textBounds.height) / 2.f;
            break;
    }

    text.setPosition(textX, textY);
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

