#pragma once

#include <iostream>
#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>
#include "serverConst.hpp"
#include "gameConst.hpp"
#include "resourceManager.hpp"
#include <unordered_map>
#include "grid.hpp"
#include "screen.hpp"

const int CELL_SIZE = 40;

/**
 * @class GameGui
 * @brief Manages the graphical user interface (GUI) for the game.
 * 
 * This class handles rendering game elements, managing player interactions, and communicating with the server.
 */
class GameGui {
private:
    sf::TcpSocket& gameServer; /**< Reference to the game server socket. */
    sf::RenderTarget& target; /**< Reference to the render target for drawing. */
    sf::TcpSocket& serverDB; /**< Reference to the database server socket. */
    std::string& currentUsername; /**< Reference to the username of the current player. */
    sf::TcpSocket& serverGameController; /**< Reference to the game controller server socket. */
    sf::RenderStates states; /**< Render states for drawing. */
    TypeGameId gameType; /**< The type of the game. */

    int idPlayer; /**< The ID of the current player. */
    int nbPlayer; /**< The number of players in the game. */
    bool isPlayer; /**< Indicates whether the current user is a player. */
    int targetedEnemyId = 1; /**< The ID of the targeted enemy. */
    bool isSelectingTarget = false; /**< Indicates whether target selection mode is active. */
    sf::Clock blinkClock; /**< Clock for managing blinking effects. */

<<<<<<< HEAD
    std::vector<Grid> grids; /**< A vector of game grids. */
    std::vector<int> scores, combos; /**< Vectors for storing player scores and combos. */
=======
    int idPlayer;
    int nbPlayer;
    bool isPlayer;
    int targetedEnemyId = 1;
    sf::Clock blinkClock; // Pour faire clignoter le contour
>>>>>>> main

    sf::RenderWindow* window = dynamic_cast<sf::RenderWindow*>(&target); /**< Pointer to the render window. */
    const sf::Font& font = ResourceManager::getInstance().getFont("default"); /**< Reference to the default font. */
    sf::Music backgroundMusic; /**< Background music for the game. */

public:
    /**
     * @brief Constructs a GameGui object.
     * 
     * @param gameServer Reference to the game server socket.
     * @param target Reference to the render target for drawing.
     * @param serverDB Reference to the database server socket.
     * @param currentUsername Reference to the username of the current player.
     * @param serverGameController Reference to the game controller server socket.
     * @param states Render states for drawing.
     * @param idPlayer The ID of the current player.
     * @param gameType The type of the game.
     */
    GameGui(sf::TcpSocket& gameServer, sf::RenderTarget& target, sf::TcpSocket& serverDB, std::string& currentUsername, sf::TcpSocket& serverGameController, sf::RenderStates states, int idPlayer, TypeGameId gameType);

    /**
     * @brief Destructor for the GameGui class.
     */
    ~GameGui();
<<<<<<< HEAD

    /**
     * @brief Draws the winner screen.
     */
    void drawWinner();

    /**
     * @brief Draws a red triangle at the specified position.
     * 
     * @param window The render window to draw in.
     * @param position The position of the triangle.
     * @param direction The direction of the triangle.
     */
    void drawRedTriangle(sf::RenderWindow& window, sf::Vector2f position, const std::string& direction);

    /**
     * @brief Draws a single game grid.
     * 
     * @param target The render target to draw in.
     * @param states The render states to apply.
     * @param grid The grid to draw.
     * @param origin The origin position for the grid.
     */
    void drawGrid(sf::RenderTarget& target, sf::RenderStates states, const Grid& grid, sf::Vector2f origin);

    /**
     * @brief Draws all game grids.
     * 
     * @param grids A vector of grids to draw.
     */
    void drawGrids(std::vector<Grid> grids);

    /**
     * @brief Draws the HUD (Heads-Up Display) for the game.
     * 
     * @param scores A vector of player scores.
     * @param combos A vector of player combos.
     */
    void drawHUD(std::vector<int> scores, std::vector<int> combos);

    /**
     * @brief Draws the game over screen.
     */
    void drawGameOver();

    /**
     * @brief Starts the game.
     */
=======
    void drawRedTriangle(sf::RenderWindow& window, sf::Vector2f position, const std::string& direction) ;
    void drawGrid(sf::RenderTarget& target, sf::RenderStates states, const Grid& grid,sf::Vector2f origin);
    void drawGrids(std::vector<Grid> grids);
    void drawHUD(std::vector<int> scores, std::vector<int> combos) const;
    void drawEndGameText(const std::string& text, const sf::Color& color) const;
>>>>>>> main
    void startGame();

    /**
     * @brief Handles victory conditions and returns the winner ID.
     * 
     * @return The ID of the winning player.
     */
    int handleVictory();

    /**
     * @brief Sends player input to the server.
     * 
     * @param input The input character.
     * @param isFinished Reference to a boolean indicating if the game is finished.
     */
    void sendInputToServer(char input, bool& isFinished);

    /**
     * @brief Gets the color corresponding to a string name.
     * 
     * @param color The name of the color.
     * @return The corresponding SFML color.
     */
    sf::Color getColor(const std::string& color);

    /**
     * @brief Applies the inverted controls bonus.
     * 
     * @param window The render window.
     * @param playerOrigin The origin position of the player.
     * @param pressedKey The key pressed by the player.
     */
    void applyBonusInvertedControls(sf::RenderWindow& window, sf::Vector2f playerOrigin, char pressedKey);

    /**
     * @brief Applies the lightning bonus.
     * 
     * @param grid The game grid.
     * @param window The render window.
     */
    void applyBonusLightning(Grid& grid, sf::RenderWindow& window);
<<<<<<< HEAD

    /**
     * @brief Applies the push lines malus.
     * 
     * @param grid The game grid.
     * @param window The render window.
     */
    void applyMalusPushLines(Grid& grid, sf::RenderWindow& window);

    /**
     * @brief Renders the game GUI.
     * 
     * @param isWindowOpen Reference to a boolean indicating if the window is open.
     * @param currentBonus The current bonus being applied.
     * @param currentMalus The current malus being applied.
     * @param effectDuration The duration of the effect.
     */
    void render(bool& isWindowOpen, const std::string& currentBonus, const std::string& currentMalus, int effectDuration);

    /**
     * @brief Displays the status panel with bonus and malus information.
     * 
     * @param window The render window.
     * @param currentBonus The current bonus being applied.
     * @param currentMalus The current malus being applied.
     * @param effectDuration The duration of the effect.
     */
    void displayStatusPanel(sf::RenderWindow& window, const std::string& currentBonus, const std::string& currentMalus, int effectDuration);

    /**
     * @brief Activates target selection mode.
     */
    void startTargetSelection();

    /**
     * @brief Deactivates target selection mode.
     */
    void stopTargetSelection();

    /**
     * @brief Checks if target selection mode is active.
     * 
     * @return True if target selection mode is active, false otherwise.
     */
    bool isTargetSelectionActive() const;
=======
    void applyMalusPushLines(Grid& grid, sf::RenderWindow& window) ;
    void render(bool& isWindowOpen, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) ;
    void displayStatusPanel(sf::RenderWindow& window, const std::string& currentBonus, const std::string& currentMalus, int effectDuration) ;
>>>>>>> main

    /**
     * @brief Selects the next target.
     * 
     * @param totalPlayers The total number of players.
     */
    void selectNextTarget(int totalPlayers);

<<<<<<< HEAD
    /**
     * @brief Gets the game type.
     * 
     * @return The type of the game.
     */
    TypeGameId getGameType() const;

    /**
     * @brief Sets the game type.
     * 
     * @param newGameType The new game type to set.
     */
    void setGameType(TypeGameId newGameType);

    /**
     * @brief Sets the targeted enemy ID.
     * 
     * @param enemyId The ID of the targeted enemy.
     */
    void setTargetedEnemy(int enemyId);

    /**
     * @brief Gets the targeted enemy ID.
     * 
     * @return The ID of the targeted enemy.
     */
    int getTargetedEnemy() const;
};
=======
    int getTargetedEnemy() const {
        return targetedEnemyId;
    }

    void setGameType(TypeGameId newGameType) {
        gameType = newGameType;
    }
    void setTargetedEnemy(int enemyId) {
        targetedEnemyId = enemyId;
    }
};
>>>>>>> main
