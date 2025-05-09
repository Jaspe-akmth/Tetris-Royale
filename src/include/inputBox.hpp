#pragma once
#include <SFML/Graphics.hpp>
#include "resourceManager.hpp"
#include <string>

/**
 * @struct InputBoxConfig
 * @brief Configuration structure for initializing an InputBox.
 * 
 * This structure contains configuration for position, size, colors, font, placeholder text, and confidentiality.
 */
struct InputBoxConfig {
    sf::Vector2f position = sf::Vector2f(0.f, 0.f); /**< The position of the input box. */
    sf::Vector2f size = sf::Vector2f(100.f, 100.f); /**< The size of the input box. */
    sf::Color color = sf::Color::White; /**< The background color of the input box. */
    std::string placeholder = "Write..."; /**< The placeholder text displayed when the input box is empty. */
    const sf::Font* font = &ResourceManager::getInstance().getFont("default"); /**< The font used for the text. */
    sf::Color stringColor = sf::Color::Black; /**< The color of the input text. */
    std::string string = ""; /**< The initial string in the input box. */
    bool isConfidential = false; /**< Indicates whether the input is confidential (e.g., password). */
};

/**
 * @class InputBox
 * @brief Represents a graphical input box for user text input.
 * 
 * This class provides functionality for rendering an input box, handling user input, and managing text.
 */
class InputBox : public sf::Drawable {
private:
    sf::RectangleShape shape; /**< The shape of the input box. */
    sf::Text text; /**< The text displayed in the input box. */
    sf::Text placeholderText; /**< The placeholder text displayed when the input box is empty. */
    bool focused; /**< Indicates whether the input box is currently focused. */
    bool isConfidential; /**< Indicates whether the input is confidential (e.g., password). */
    std::string currentInput; /**< The current input string for logic purposes. */

public:
    /**
     * @brief Constructs an InputBox object with the specified configuration.
     * 
     * @param config The configuration for the input box.
     */
    InputBox(InputBoxConfig config);

    /**
     * @brief Destructor for the InputBox class.
     */
    ~InputBox();

    /**
     * @brief Draws the input box on the specified render target.
     * 
     * @param target The render target to draw on.
     * @param states The render states to apply during drawing.
     */
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    /**
     * @brief Checks if the mouse is hovering over the input box.
     * 
     * @param mousePos The position of the mouse.
     * @return True if the mouse is hovering over the input box, false otherwise.
     */
    bool hovering(sf::Vector2f mousePos) const;

    /**
     * @brief Handles events such as mouse clicks and keyboard input for the input box.
     * 
     * @param event The SFML event to handle.
     */
    void handleEvent(const sf::Event& event);

    /**
     * @brief Sets the font size of the text in the input box.
     * 
     * @param fontSize The new font size to set.
     */
    void setFontSize(int fontSize);

    /**
     * @brief Adds a character to the current input string.
     * 
     * @param charToAdd The character to add.
     */
    void addChar(char charToAdd);

    /**
     * @brief Removes the last character from the current input string.
     */
    void removeLastChar();

    /**
     * @brief Clears the current input string.
     */
    void clear();

    /**
     * @brief Gets the current input string.
     * 
     * @return The current input string.
     */
    std::string getString() const;

    /**
     * @brief Checks if the input box is currently focused.
     * 
     * @return True if the input box is focused, false otherwise.
     */
    bool getFocused() const;

    /**
     * @brief Sets the current input string.
     * 
     * @param newString The new string to set.
     */
    void setString(std::string newString);

    /**
     * @brief Sets whether the input box is focused.
     * 
     * @param newFocused True to focus the input box, false to unfocus it.
     */
    void setIsFocused(bool newFocused);

    /**
     * @brief Sets whether the input is confidential (e.g., for passwords).
     * 
     * @param value True if the input is confidential, false otherwise.
     */
    void setIsConfidential(bool value);
     void setColor(const sf::Color& color);
};
