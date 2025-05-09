#pragma once
#include "SFML/Graphics.hpp"
#include <functional>
#include <iostream>

/**
 * @struct ButtonConfig
 * @brief Configuration structure for initializing a Button.
 * 
 * This structure contains default values for position, size, color, and a callback function.
 */
struct ButtonConfig {
    sf::Vector2f position = sf::Vector2f(0.f, 0.f); /**< The position of the button. */
    sf::Vector2f size = sf::Vector2f(100.f, 100.f); /**< The size of the button. */
    sf::Color color = sf::Color::White; /**< The color of the button. */
    std::function<void()> callback = []() { /**< The callback function triggered when the button is clicked. */
        std::cout << "Button is clicked" << std::endl;
    };
};

/**
 * @class Button
 * @brief Represents a graphical button with customizable properties and behavior.
 * 
 * This class provides functionality for rendering a button, handling events, and triggering callbacks.
 */
class Button : public sf::Drawable {
    private:
        sf::RectangleShape shape; /**< The shape of the button. */

    protected:
        /**
         * @brief Gets the shape of the button.
         * 
         * @return The rectangle shape of the button.
         */
        sf::RectangleShape getShape();

        std::function<void()> callback; /**< The callback function triggered when the button is clicked. */

    public:
        /**
         * @brief Constructs a Button object with the specified configuration.
         * 
         * @param config The configuration for the button.
         */
        Button(const ButtonConfig& config);

        /**
         * @brief Destructor for the Button class.
         */
        ~Button();

        /**
         * @brief Draws the button to the specified render target.
         * 
         * @param target The render target to draw to.
         * @param states The render states to apply during drawing.
         */
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

        /**
         * @brief Checks if the mouse is hovering over the button.
         * 
         * @param pos The position of the mouse.
         * @return True if the mouse is hovering over the button, false otherwise.
         */
        bool hovering(sf::Vector2f pos);

        /**
         * @brief Handles events such as mouse clicks for the button.
         * 
         * @param event The SFML event to handle.
         */
        void handleEvent(const sf::Event& event);

        // Getters

        /**
         * @brief Gets the position of the button.
         * 
         * @return The position of the button as a 2D vector.
         */
        sf::Vector2f getPosition() const;

        /**
         * @brief Gets the width of the button.
         * 
         * @return The width of the button as an integer.
         */
        int getWidth() const;

        /**
         * @brief Gets the height of the button.
         * 
         * @return The height of the button as an integer.
         */
        int getHeight() const;

        /**
         * @brief Gets the size of the button.
         * 
         * @return The size of the button as a 2D vector.
         */
        sf::Vector2f getSize() const;

        /**
         * @brief Gets the color of the button.
         * 
         * @return The color of the button.
         */
        sf::Color getColor() const;

        // Setters

        /**
         * @brief Sets the position of the button.
         * 
         * @param newPosition The new position to set.
         */
        virtual void setPosition(const sf::Vector2f& newPosition);

        /**
         * @brief Sets the width of the button.
         * 
         * @param newWidth The new width to set.
         */
        void setWidth(const int& newWidth);

        /**
         * @brief Sets the height of the button.
         * 
         * @param newHeight The new height to set.
         */
        void setHeight(const int& newHeight);

        /**
         * @brief Sets the size of the button.
         * 
         * @param newSize The new size to set.
         */
        void setSize(const sf::Vector2f& newSize);

        /**
         * @brief Sets the color of the button.
         * 
         * @param newColor The new color to set.
         */
        void setColor(const sf::Color& newColor);

        /**
         * @brief Sets the callback function for the button.
         * 
         * @param newCallback The new callback function to set.
         */
        void setCallback(const std::function<void()> newCallback);
};
