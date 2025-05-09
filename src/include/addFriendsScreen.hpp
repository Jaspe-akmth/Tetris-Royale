#pragma once
#include "screen.hpp"
#include "screenManager.hpp"

/**
 * @class AddFriendsScreen
 * @brief Represents the screen for adding friends in the application.
 *
 * Inherits from Screen and handles the user interface for adding friends, including buttons
 * and input fields for entering friend information. Communicates with the server for validation
 * and managing the friend list.
 */
class AddFriendsScreen: public Screen{
private:
    /**
     * @brief Vector of text buttons displayed on the Add Friends screen.
     *
     * Holds all the text buttons used for user interaction on the screen.
     */
    std::vector<TextButton> buttonVector;
    /**
     * @brief Vector of input boxes for entering friend details.
     *
     * Holds input fields for entering the username or other information required to add a friend.
     */
    std::vector<InputBox> inputBoxVector;
public:
    /**
     * @brief Constructs an AddFriendsScreen object.
     *
     * Initializes the Add Friends screen with the necessary UI components and server connections.
     *
     * @param screenManager Pointer to the ScreenManager that manages screen transitions.
     * @param serverDB A reference to the server's database connection for friend-related operations.
     * @param currentUsername A reference to the current username string, used for tracking the logged-in user.
     */
    AddFriendsScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, std::string& currentUsername);

    ~AddFriendsScreen();

    /**
     * @brief Handles input events, such as button clicks or text input.
     *
     * Processes events like mouse clicks or keyboard input that affect the Add Friends screen.
     *
     * @param event The event that occurred, passed from the main event loop.
     */
    void handleEvent(const sf::Event& event) override;

    /**
     * @brief Draws the Add Friends screen to the render target.
     *
     * Draws the user interface elements for adding friends to the screen.
     *
     * @param target The render target to draw to.
     * @param states The render states, including transformations, that are applied to the drawing.
     */
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

