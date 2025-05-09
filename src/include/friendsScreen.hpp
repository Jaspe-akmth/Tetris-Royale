#pragma once
#include "screenInclude.hpp"
#include "globalState.hpp"

/**
 * @class FriendsScreen
 * @brief Represents a screen for managing friends in the application.
 * 
 * This class is responsible for handling the user interface and interactions
 * related to managing friends. It inherits from the base `Screen` class.
 */
class FriendsScreen : public Screen {
    private:
        /**
         * @brief A vector of buttons displayed on the screen.
         */
        std::vector<TextButton> buttonVector;

    public:
        /**
         * @brief Constructs a FriendsScreen object.
         * 
         * @param screenManager Pointer to the screen manager that handles screen transitions.
         */
        FriendsScreen(ScreenManager* screenManager);

        /**
         * @brief Destructor for the FriendsScreen class.
         */
        ~FriendsScreen();

        /**
         * @brief Handles user input events.
         * 
         * This function processes events such as mouse clicks or keyboard input
         * to interact with the screen's elements.
         * 
         * @param event The SFML event to handle.
         */
        void handleEvent(const sf::Event& event) override;

        /**
         * @brief Draws the screen's elements to the target.
         * 
         * This function is responsible for rendering the screen's UI components
         * to the specified render target.
         * 
         * @param target The render target to draw to.
         * @param states The render states to apply during drawing.
         */
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
