<<<<<<< HEAD
#pragma once

#include "screen.hpp"
#include "screenManager.hpp"
#include "textButton.hpp"

#include <SFML/Graphics.hpp>
#include <iostream>

/**
 * @class GameMenuScreen
 * @brief Represents the game menu screen in the application.
 * 
 * This class is responsible for managing the user interface and interactions
 * on the game menu screen. It inherits from the base `Screen` class.
 */
class GameMenuScreen : public Screen {
    private:
        /**
         * @brief A vector of buttons displayed on the screen.
         */
        std::vector<TextButton> buttonVector;

        /**
         * @brief Indicates whether the current user is a player.
         */
        bool isPlayer = false;

    public:
        /**
         * @brief Constructs a GameMenuScreen object.
         * 
         * @param screenManager Pointer to the screen manager that handles screen transitions.
         */
        GameMenuScreen(ScreenManager* screenManager);

        /**
         * @brief Destructor for the GameMenuScreen class.
         */
        ~GameMenuScreen();

        /**
         * @brief Sets whether the current user is a player.
         * 
         * @param value True if the user is a player, false otherwise.
         */
        void setIsPlayer(bool value) { isPlayer = value; }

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
=======
#pragma once

#include "screen.hpp"
#include "screenManager.hpp"
#include "textButton.hpp"

#include <SFML/Graphics.hpp>

#include <iostream>

class GameMenuScreen : public Screen {
    std::vector<TextButton> buttonVector;
    bool isPlayer = false;
    public:
        GameMenuScreen(ScreenManager* screenManager);
        ~GameMenuScreen();

        void setIsPlayer(bool value) { isPlayer = value; }
        void handleEvent(const sf::Event& event) override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
>>>>>>> main
