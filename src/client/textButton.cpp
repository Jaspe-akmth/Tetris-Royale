#include "../include/textButton.hpp"

// Constructor: initializes the button and sets the text string, font, and color
TextButton::TextButton(const TextButtonConfig& config)
        : Button(config.baseConfig) {
    text.setFont(*config.font);                  // Set the font
    setString(config.string);                    // Set the string content
    setStringColor(config.stringColor);          // Set the text color
}

// Destructor (no dynamic resource to release)
TextButton::~TextButton() {}

// Draw the button background and the text on top of it
void TextButton::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    Button::draw(target, states);  // Draw base button shape
    target.draw(text, states);     // Draw text on top
}

// Re-center the text inside the button
void TextButton::updateStringPosition() {
    sf::FloatRect buttonBounds = getShape().getGlobalBounds(); // Get size/position of button
    sf::FloatRect textBounds = text.getLocalBounds();          // Get text dimensions

    // Set origin to the center of the text rectangle for accurate centering
    text.setOrigin(
            textBounds.left + textBounds.width / 2.f,
            textBounds.top + textBounds.height / 2.f
    );

    // Place the text in the middle of the button
    text.setPosition(
            buttonBounds.left + buttonBounds.width / 2.f,
            buttonBounds.top + buttonBounds.height / 2.f
    );
}

// Getter for the button's text content
std::string TextButton::getString() const {
    return text.getString();
}

// Getter for the text color
sf::Color TextButton::getStringColor() const {
    return text.getFillColor();
}

// Getter for the alignment property (not currently used in rendering)
Alignment TextButton::getAlignment() const {
    return alignment;
}

// Setter for the text content, automatically updates its position
void TextButton::setString(const std::string& newString) {
    text.setString(newString);
    updateStringPosition(); // Recenter text
}

// Setter for the text color
void TextButton::setStringColor(const sf::Color& newColor) {
    text.setFillColor(newColor);
}

// Override base Button::setPosition to also reposition text
void TextButton::setPosition(const sf::Vector2f& newPosition) {
    Button::setPosition(newPosition);
    updateStringPosition();
}

// Setter for the alignment
void TextButton::setAlignment(const Alignment& newAlignment) {
    alignment = newAlignment;
}
