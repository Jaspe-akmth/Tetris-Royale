#include "../include/iconButton.hpp"

IconButton::IconButton(const IconButtonConfig& config)
: Button(config.baseConfig) {
    if (!iconTexture.loadFromFile(config.iconPath)) {
        throw std::runtime_error("Failed to load icon texture: " + config.iconPath);
    }

    iconSprite.setTexture(iconTexture);
    iconSprite.setScale(config.iconScale);
    setIconPosition();
}

void IconButton::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    Button::draw(target, states);
    target.draw(iconSprite, states);
}

void IconButton::setIconPosition() {
    sf::FloatRect buttonBounds = getShape().getGlobalBounds();
    sf::FloatRect iconBounds = iconSprite.getGlobalBounds();

    float iconX = buttonBounds.left + (buttonBounds.width - iconBounds.width) / 2.f;
    float iconY = buttonBounds.top + (buttonBounds.height - iconBounds.height) / 2.f;

    iconSprite.setPosition(iconX, iconY);
}

void IconButton::setPosition(const sf::Vector2f& newPosition) {
    Button::setPosition(newPosition);
    setIconPosition();
}
