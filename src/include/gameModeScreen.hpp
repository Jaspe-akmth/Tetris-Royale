#pragma once
#include "screen.hpp"
#include "screenManager.hpp"
//#include "gameGui.hpp"

#include "textButton.hpp"
#include "inputBox.hpp"

/**
 * @class GameModeScreen
 * @brief Represents the screen for selecting and configuring game modes.
 * 
 * This class is responsible for managing the user interface and interactions
 * related to selecting game modes, setting player limits, and launching matchmaking.
 */
class GameModeScreen : public Screen {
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
         * @brief Indicates whether the game should be launched.
         */
        bool launchGame = false;

        /**
         * @brief Indicates whether the current user is a player.
         */
        bool isPlayer = true;

        /**
         * @brief The maximum number of players allowed in the game.
         */
        int maxPlayers = 0;
        
        /**
         * @brief if the input is valid 
         */
        bool isInputValid = false;
        /**
         * @brief Launches the matchmaking process.
         * 
         * This function handles the setup and communication required to start matchmaking.
         * 
         * @param serverGameController Reference to the game controller server socket.
         * @param gameServer Reference to the game server socket.
         * @param packet The SFML packet used for communication.
         * @param screenManager Pointer to the screen manager that handles screen transitions.
         * @param currentUsername Reference to the username of the current player.
         */
        void launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet, ScreenManager* screenManager, std::string& currentUsername);

    public:
        /**
         * @brief Constructs a GameModeScreen object.
         * 
         * @param screenManager Pointer to the screen manager that handles screen transitions.
         * @param serverGameController Reference to the game controller server socket.
         * @param gameServer Reference to the game server socket.
         * @param currentUsername Reference to the username of the current player.
         */
        GameModeScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, std::string& currentUsername);

        /**
         * @brief Destructor for the GameModeScreen class.
         */
        ~GameModeScreen();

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
         * @brief Draws the screen's elements to the target.
         * 
         * This function is responsible for rendering the screen's UI components
         * to the specified render target.
         * 
         * @param target The render target to draw to.
         * @param states The render states to apply during drawing.
         */
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

        /**
         * @brief Converts the maximum players input to an integer.
         */
        void maxPlayersToInt();

        /**
         * @brief Sets the maximum number of players allowed in the game.
         * 
         * @param maxPlayers The maximum number of players.
         */
        void setMaxPlayers(int maxPlayers) { this->maxPlayers = maxPlayers; }

        /**
         * @brief Sets whether the game should be launched.
         * 
         * @param launch True if the game should be launched, false otherwise.
         */
        void setLaunchGame(bool launch) { launchGame = launch; }

        /**
         * @brief Gets whether the game should be launched.
         * 
         * @return True if the game should be launched, false otherwise.
         */
        bool getLaunchGame() { return launchGame; }
};
