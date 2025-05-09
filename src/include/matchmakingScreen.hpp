<<<<<<< HEAD
#pragma once 

#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <vector>
#include <string>
#include "serverConst.hpp"
#include "screenInclude.hpp"
#include "textButton.hpp"

/**
 * @class MatchmakingScreen
 * @brief Represents the matchmaking screen in the application.
 * 
 * This class manages the user interface and interactions for matchmaking, including displaying players,
 * observers, and game-related information. It inherits from the base `Screen` class.
 */
class MatchmakingScreen : public Screen {
    private:
        bool launchGame = false; /**< Indicates whether the game should be launched. */
        int idPlayer = 0; /**< The ID of the current player. */
        int gamePort = 0; /**< The port number of the game. */
        
        TypeGameId gameType; /**< The type of the game. */
        sf::TcpSocket& gameServer; /**< Reference to the game server socket. */
        std::vector<std::string> listPlayers; /**< List of players in the matchmaking. */
        std::vector<std::string> listObservers; /**< List of observers in the matchmaking. */
        std::vector<TextButton> buttonVector; /**< A vector of buttons displayed on the screen. */

    public: 
        /**
         * @brief Constructs a MatchmakingScreen object.
         * 
         * @param screenManager Pointer to the screen manager for handling screen transitions.
         * @param serverGame Reference to the game server socket.
         * @param window Reference to the render window.
         */
        MatchmakingScreen(ScreenManager* screenManager, sf::TcpSocket& serverGame, sf::RenderWindow& window);

        /**
         * @brief Destructor for the MatchmakingScreen class.
         */
        ~MatchmakingScreen();

        /**
         * @brief Receives the player ID from a packet.
         * 
         * @param packet The SFML packet containing the player ID.
         */
        void receiveIdPlayer(sf::Packet packet);

        /**
         * @brief Draws the list of players and observers on the screen.
         * 
         * @param target The render target to draw to.
         * @param states The render states to apply during drawing.
         */
        void drawPlayerObserver(sf::RenderTarget& target, sf::RenderStates states) const;

        /**
         * @brief Retrieves matchmaking information from the server.
         */
        void retrieveMatchmaking();

        /**
         * @brief Handles user input events.
         * 
         * This function processes events such as mouse clicks or keyboard input
         * to interact with the matchmaking screen's elements.
         * 
         * @param event The SFML event to handle.
         */
        void handleEvent(const sf::Event& event) override;

        /**
         * @brief Draws the matchmaking screen elements to the target.
         * 
         * This function is responsible for rendering the matchmaking UI components
         * to the specified render target.
         * 
         * @param target The render target to draw to.
         * @param states The render states to apply during drawing.
         */
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

        /**
         * @brief Sets the player ID.
         * 
         * @param id The player ID to set.
         */
        void setIdPlayer(int id) { idPlayer = id; }

        /**
         * @brief Gets the player ID.
         * 
         * @return The player ID.
         */
        int getIdPlayer() { return idPlayer; }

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

        /**
         * @brief Draws the game port on the screen.
         * 
         * @param target The render target to draw to.
         * @param states The render states to apply during drawing.
         */
        void drawGamePort(sf::RenderTarget& target, sf::RenderStates states) const;

        /**
         * @brief Sets the game port.
         * 
         * @param port The port number to set.
         */
        void setGamePort(int port) { gamePort = port; }

        /**
         * @brief Gets the game port.
         * 
         * @return The port number of the game.
         */
        int getGamePort() const { return gamePort; }

        /**
         * @brief Gets the game type.
         * 
         * @return The type of the game.
         */
        TypeGameId getGameType() const { return gameType; }

        /**
         * @brief Sets the game type.
         * 
         * @param type The type of the game to set.
         */
        void setGameType(TypeGameId type) { gameType = type; }
};
=======
#pragma once 

#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <vector>
#include <string>
#include "serverConst.hpp"
#include "screenInclude.hpp"
#include "textButton.hpp"

// Déclaration de la fonction matchmaking
class MatchmakingScreen: public Screen{
    private:
        bool launchGame = false;
        int idPlayer = 0;
        int gamePort = 0;
        
        TypeGameId gameType;
        sf::TcpSocket& gameServer;
        std::vector<std::string> listPlayers;
        std::vector<std::string> listObservers;
        std::vector<TextButton> buttonVector; 
    public: 
        MatchmakingScreen(ScreenManager* screenManager, sf::TcpSocket& serverGame, sf::RenderWindow& window);
        ~MatchmakingScreen();

        void receiveIdPlayer(sf::Packet packet);
        void drawPlayerObserver(sf::RenderTarget& target, sf::RenderStates states) const;
        void retrieveMatchmaking();
        void handleEvent(const sf::Event& event) override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

        void setIdPlayer(int id){idPlayer = id;};
        int getIdPlayer(){return idPlayer;};
        void setLaunchGame(bool launch){launchGame = launch;};
        bool getLaunchGame(){return launchGame;};

        void drawGamePort(sf::RenderTarget& target, sf::RenderStates states) const;
        void setGamePort(int port) { gamePort = port; }
        int getGamePort() const { return gamePort; }   
        TypeGameId getGameType() const { return gameType; }
        void setGameType(TypeGameId type) { gameType = type; }
};
>>>>>>> main
