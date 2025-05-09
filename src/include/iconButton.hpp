#pragma once
#include <SFML/Graphics.hpp>
#include "button.hpp"
#include "resourceManager.hpp"
#include <string>

/**
 * @struct IconButtonConfig
 * @brief Configuration structure for initializing an IconButton.
 * 
 * This structure contains configuration for the base button, the icon path, and the icon scale.
 */
struct IconButtonConfig {
    ButtonConfig baseConfig; /**< Configuration for the base button. */
    std::string iconPath = ""; /**< Path to the icon image file. */
    sf::Vector2f iconScale = {1.f, 1.f}; /**< Scale of the icon. */
};

/**
 * @class IconButton
 * @brief Represents a button with an icon.
 * 
 * This class extends the `Button` class to include an icon, providing additional functionality for graphical buttons.
 */
class IconButton : public Button {
public:
    /**
     * @brief Constructs an IconButton object.
     * 
     * @param config The configuration for the icon button.
     */
    IconButton(const IconButtonConfig& config);

    /**
     * @brief Default destructor for the IconButton class.
     */
    ~IconButton() = default;

    /**
     * @brief Draws the icon button on the specified render target.
     * 
     * @param target The render target to draw on.
     * @param states The render states to apply during drawing.
     */
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    /**
     * @brief Sets the position of the icon relative to the button.
     */
    void setIconPosition();

    /**
     * @brief Sets the position of the button and updates the icon's position.
     * 
     * @param newPosition The new position to set for the button.
     */
    void setPosition(const sf::Vector2f& newPosition) override;

private:
    sf::Texture iconTexture; /**< The texture of the icon. */
    sf::Sprite iconSprite; /**< The sprite representing the icon. */
};
