#pragma once
#include "textButton.hpp"
#include "inputBox.hpp"
#include "screenManager.hpp"
#include "serverConst.hpp"
#include <SFML/Network.hpp>

#include <vector>
#include <string>

/**
 * @class AccountScreen
 * @brief Represents the screen for user account management in the application.
 *
 * Inherits from Screen and handles the user interface for account creation or login,
 * including buttons and input fields. Communicates with server-side services for
 * account data and game control.
 */

class AccountScreen: public Screen{
private:
    /**
     * @brief Vector of text buttons displayed on the account screen.
     *
     * This holds all the text buttons used for user interaction on the account screen.
     */
    std::vector<TextButton> buttonVector;
    /**
     * @brief Vector of input boxes for entering user data (e.g., username, password).
     *
     * This holds all the input fields available for the user to enter their credentials or other account information.
     */
    std::vector<InputBox> inputBoxVector;

public:
    /**
     * @brief Constructs an AccountScreen object.
     *
     * Initializes the account screen with necessary UI components and server connections.
     *
     * @param screenManager Pointer to the ScreenManager that manages screen transitions.
     * @param serverDB A reference to the server's database connection for account verification.
     * @param serverGameController A reference to the server's game controller for handling gameplay interactions.
     * @param currentUsername A reference to the current username string for the logged-in user.
     */
    AccountScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, sf::TcpSocket& serverGameController, std::string& currentUsername);

    virtual ~AccountScreen();

    /**
     * @brief Handles input events, such as button clicks or text input.
     *
     * This method processes events like mouse clicks or keyboard input that affect the account screen.
     *
     * @param event The event that occurred, passed from the main event loop.
     */
    void handleEvent(const sf::Event& event);

    /**
     * @brief Draws the account screen to the render target.
     *
     * This method draws the account screen UI elements to the screen.
     *
     * @param target The render target to draw to.
     * @param states The render states, including transformations, that are applied to the drawing.
     */
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

