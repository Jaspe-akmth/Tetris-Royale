#pragma once
#include "screen.hpp"
#include "screenManager.hpp"

/**
 * @class DeleteFriendsScreen
 * @brief Represents a screen for deleting friends in the application.
 * 
 * This class is responsible for managing the user interface and interactions
 * related to deleting friends. It inherits from the base `Screen` class.
 */
class DeleteFriendsScreen: public Screen {
    private:
        /**
         * @brief A vector of buttons displayed on the screen.
         */
        std::vector<TextButton> buttonVector;

        /**
         * @brief A vector of input boxes displayed on the screen.
         */
        std::vector<InputBox> inputBoxVector;

    public:
        /**
         * @brief Constructs a DeleteFriendsScreen object.
         * 
         * @param screenManager Pointer to the screen manager that handles screen transitions.
         * @param serverDB Reference to the TCP socket used for communication with the server database.
         * @param currentUsername Reference to the username of the currently logged-in user.
         */
        DeleteFriendsScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, std::string& currentUsername);

        /**
         * @brief Destructor for the DeleteFriendsScreen class.
         */
        ~DeleteFriendsScreen();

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

