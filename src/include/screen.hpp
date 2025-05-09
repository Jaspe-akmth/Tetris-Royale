<<<<<<< HEAD
#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>

class ScreenManager;

/**
 * @class Screen
 * @brief Abstract base class for all screens in the application.
 * 
 * This class provides a common interface for handling events and rendering screens.
 * It is intended to be inherited by specific screen implementations.
 */
class Screen : public sf::Drawable {
    public:
        /**
         * @brief Constructs a Screen object.
         */
        Screen();

        /**
         * @brief Virtual destructor for the Screen class.
         */
        virtual ~Screen();

        /**
         * @brief Handles user input events.
         * 
         * This pure virtual function must be implemented by derived classes
         * to process events such as mouse clicks or keyboard input.
         * 
         * @param event The SFML event to handle.
         */
        virtual void handleEvent(const sf::Event& event) = 0;

        /**
         * @brief Draws the screen's elements to the target.
         * 
         * This pure virtual function must be implemented by derived classes
         * to render the screen's UI components to the specified render target.
         * 
         * @param target The render target to draw to.
         * @param states The render states to apply during drawing.
         */
        virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override = 0;

        // Uncomment and implement if needed:
        // /**
        //  * @brief Updates the screen's state.
        //  * 
        //  * This pure virtual function can be implemented by derived classes
        //  * to update the screen's state, such as animations or game logic.
        //  */
        // virtual void update() = 0;
};
=======
#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>

class ScreenManager;

class Screen: public sf::Drawable{
    public:
        Screen();
        virtual ~Screen();

        virtual void handleEvent(const sf::Event& event) = 0;
        virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override=0;
        //        virtual void update() = 0;
};
>>>>>>> main
