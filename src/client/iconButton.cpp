#include "../include/iconButton.hpp"

// Constructor: initializes a Button with base config and sets up the icon
IconButton::IconButton(const IconButtonConfig& config)
        : Button(config.baseConfig) {
    // Load icon texture from the specified file path
    if (!iconTexture.loadFromFile(config.iconPath)) {
        throw std::runtime_error("Failed to load icon texture: " + config.iconPath);
    }

    // Set the texture and scaling for the icon sprite
    iconSprite.setTexture(iconTexture);
    iconSprite.setScale(config.iconScale);

    // Center the icon within the button
    setIconPosition();
}

// Draw the button and its icon
void IconButton::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    Button::draw(target, states);        // Draw the base button
    target.draw(iconSprite, states);     // Then draw the icon on top
}

// Recalculate the icon's position to keep it centered inside the button
void IconButton::setIconPosition() {
    sf::FloatRect buttonBounds = getShape().getGlobalBounds(); // Get size and position of the button
    sf::FloatRect iconBounds = iconSprite.getGlobalBounds();   // Get current size of the icon

    // Calculate centered position
    float iconX = buttonBounds.left + (buttonBounds.width - iconBounds.width) / 2.f;
    float iconY = buttonBounds.top + (buttonBounds.height - iconBounds.height) / 2.f;

    iconSprite.setPosition(iconX, iconY); // Set the new position
}

// Override Button::setPosition to also reposition the icon accordingly
void IconButton::setPosition(const sf::Vector2f& newPosition) {
    Button::setPosition(newPosition); // Update button position
    setIconPosition();                // Re-center icon
}
