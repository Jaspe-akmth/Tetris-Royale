<<<<<<< HEAD
#pragma once
#include "screenManager.hpp" // Updated to include screenManager instead of screenInclude

#include <vector>
#include "textButton.hpp"
#include "inputBox.hpp"

/**
 * @class JoinGameScreen
 * @brief Represents the screen for joining a game.
 * 
 * This class manages the user interface and interactions for joining a game, including input fields and buttons.
 * It inherits from the base `Screen` class.
 */
class JoinGameScreen : public Screen {
    private:
        /**
         * @brief A vector of buttons displayed on the screen.
         */
        std::vector<TextButton> buttonVector;

        /**
         * @brief A vector of input boxes displayed on the screen.
         */
        std::vector<InputBox> inputBoxVector;

        /**
         * @brief Indicates whether the current user is a player.
         */
        bool isPlayer = true;

    public:
        /**
         * @brief Constructs a JoinGameScreen object.
         * 
         * @param screenManager Pointer to the screen manager that handles screen transitions.
         * @param serverGameController Reference to the game controller server socket.
         * @param serverGame Reference to the game server socket.
         * @param currentUsername Reference to the username of the current player.
         */
        JoinGameScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& serverGame, std::string& currentUsername);

        /**
         * @brief Destructor for the JoinGameScreen class.
         */
        ~JoinGameScreen();

        /**
         * @brief Draws the screen's elements to the target.
         * 
         * This function is responsible for rendering the screen's UI components
         * to the specified render target.
         * 
         * @param target The render target to draw to.
         * @param states The render states to apply during drawing.
         */
        void draw(sf::RenderTarget& target, sf::RenderStates states) const;

        /**
         * @brief Handles user input events.
         * 
         * This function processes events such as mouse clicks or keyboard input
         * to interact with the screen's elements.
         * 
         * @param event The SFML event to handle.
         */
        void handleEvent(const sf::Event& event);

        /**
         * @brief Launches the matchmaking process for joining a game.
         * 
         * This function handles the setup and communication required to join a game.
         * 
         * @param serverGameController Reference to the game controller server socket.
         * @param gameServer Reference to the game server socket.
         * @param packet The SFML packet used for communication.
         * @param screenManager Pointer to the screen manager that handles screen transitions.
         * @param isPlayer Indicates whether the current user is a player.
         * @param currentUsername Reference to the username of the current player.
         */
        void launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet, ScreenManager* screenManager, bool isPlayer, std::string& currentUsername);
};
=======
#pragma once
#include "screenInclude.hpp" //TODO Should be screenManager

class JoinGameScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector;
        std::vector<InputBox> inputBoxVector;
        bool isPlayer = true;
    public:
        JoinGameScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& serverGame, std::string& currentUsername);
        ~JoinGameScreen();

        void draw(sf::RenderTarget& target, sf::RenderStates states) const;
        void handleEvent(const sf::Event& event);
        void launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet, ScreenManager* screenManager, bool isPlayer, std::string& currentUsername);
};
>>>>>>> main
