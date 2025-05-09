#pragma once
#include <SFML/Graphics.hpp>
#include "button.hpp"
#include "resourceManager.hpp"
#include <string>

/**
 * @enum Alignment
 * @brief Represents the alignment of the text within the button.
 */
enum class Alignment {
    Left,   /**< Align the text to the left. */
    Center  /**< Center the text within the button. */
};

/**
 * @struct TextButtonConfig
 * @brief Configuration structure for creating a `TextButton`.
 * 
 * This structure contains properties such as the base button configuration,
 * the text string, font, color, and alignment.
 */
struct TextButtonConfig {
    ButtonConfig baseConfig; /**< The base configuration for the button. */
    std::string string = "TEXT BUTTON"; /**< The text displayed on the button. */
    const sf::Font* font = &ResourceManager::getInstance().getFont("default"); /**< The font used for the text. */
    sf::Color stringColor = sf::Color::Black; /**< The color of the text. */
    Alignment alignment = Alignment::Center; /**< The alignment of the text. */
};

/**
 * @class TextButton
 * @brief Represents a button with text in the application.
 * 
 * This class extends the `Button` class and provides functionality for rendering
 * and managing buttons with text, including alignment and color customization.
 */
class TextButton : public Button {
public:
    /**
     * @brief Constructs a `TextButton` object with the specified configuration.
     * 
     * @param config The configuration for the text button.
     */
    TextButton(const TextButtonConfig& config);

    /**
     * @brief Destructor for the `TextButton` class.
     */
    ~TextButton();

    /**
     * @brief Draws the text button on the specified render target.
     * 
     * @param target The render target to draw on.
     * @param states The render states to apply during drawing.
     */
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    /**
     * @brief Updates the position of the text based on the alignment.
     */
    void updateStringPosition();

    // Getters

    /**
     * @brief Gets the text string displayed on the button.
     * 
     * @return The text string.
     */
    std::string getString() const;

    /**
     * @brief Gets the color of the text.
     * 
     * @return The color of the text.
     */
    sf::Color getStringColor() const;

    /**
     * @brief Gets the alignment of the text.
     * 
     * @return The alignment of the text.
     */
    Alignment getAlignment() const;

    // Setters

    /**
     * @brief Sets the text string displayed on the button.
     * 
     * @param newString The new text string.
     */
    void setString(const std::string& newString);

    /**
     * @brief Sets the color of the text.
     * 
     * @param newColor The new color for the text.
     */
    void setStringColor(const sf::Color& newColor);

    /**
     * @brief Sets the position of the button.
     * 
     * @param newPosition The new position for the button.
     */
    void setPosition(const sf::Vector2f& newPosition) override;

    /**
     * @brief Sets the alignment of the text.
     * 
     * @param newAlignment The new alignment for the text.
     */
    void setAlignment(const Alignment& newAlignment);

private:
    sf::Text text; /**< The SFML text object for rendering the button's text. */
    Alignment alignment; /**< The alignment of the text within the button. */
};
