#pragma once

#include <vector>
#include <string>
#include <random>
#include <chrono>

#include "ncursesw/cursesw.h"
#include <SFML/Network.hpp>
#include <locale.h>

#include "grid.hpp"
#include "gameConst.hpp"

/**
 * @class Game
 * @brief Represents the base class for a game, providing core functionality for game mechanics.
 * 
 * This class includes methods for managing the game state, player actions, scoring, and grid updates.
 */
class Game {
    private:
        /**
         * @enum stateType
         * @brief Represents the state of the game.
         */
        enum stateType {
            ONGOING, /**< The game is ongoing. */
            GAME_OVER, /**< The game is over. */
            MATCHMAKING /**< The game is in matchmaking mode. */
        };

        static int countId; /**< Static counter for generating unique game IDs. */
        int gameId; /**< The unique ID of the game. */
        stateType state; /**< The current state of the game. */
        float speed = 1.5; /**< The speed of the game. */
        std::chrono::time_point<std::chrono::steady_clock> lastTime = std::chrono::steady_clock::now(); /**< The last recorded time for game updates. */
        Tetriminos tetriminos; /**< The current Tetriminos in the game. */
        bool checkEndGame(); /**< Checks if the game has ended. */
        Grid grid; /**< The game grid. */
        int speedCounter = 0; /**< Counter for managing speed-related updates. */
        int clearedLines = 0; /**< The number of lines cleared in the game. */
        int targetedPlayerSpell = 0; /**< The targeted player for a spell. */

    protected:
        /**
         * @struct Player
         * @brief Represents a player in the game, including score and combo.
         */
        struct Player {
            int score = 0; /**< The player's score. */
            int combo = 0; /**< The player's combo count. */
        };

        Player player; /**< The player object. */

    public:
        /**
         * @brief Constructs a Game object.
         */
        Game();

        /**
         * @brief Destructor for the Game class.
         */
        ~Game();

        /**
         * @brief Starts the game party.
         */
        void startParty();

        /**
         * @brief Handles user actions based on input.
         * 
         * @param input The user input.
         */
        virtual void userAction(int input);

        /**
         * @brief Inserts a new Tetriminos into the game.
         */
        void insertTetriminos();

        /**
         * @brief Generates a new Tetriminos.
         * 
         * This method can be overridden by derived classes.
         */
        virtual void generateNewTetrimino();

        /**
         * @brief Handles the landing of a Tetriminos.
         * 
         * This method can be overridden by derived classes.
         */
        virtual void tetriminosLanding();

        /**
         * @brief Computes the score based on the number of lines broken.
         * 
         * @param numberLinesBreak The number of lines broken.
         */
        virtual void computingScore(int numberLinesBreak);

        /**
         * @brief Refreshes the game grid.
         */
        virtual void refreshGrid();

        /**
         * @brief Refreshes the game grid (alternative implementation).
         */
        void refreshGrid_();

        /**
         * @brief Executes a power in the game.
         * 
         * This method can be overridden by derived classes.
         * 
         * @param type The type of power to execute.
         */
        virtual void executePower(Power type) {}

        // Getters

        /**
         * @brief Gets the player object.
         * 
         * @return A reference to the player object.
         */
        Player& getPlayer();

        /**
         * @brief Gets the game grid.
         * 
         * @return A reference to the game grid.
         */
        Grid& getGrid();

        /**
         * @brief Gets the current state of the game.
         * 
         * @return The current state of the game.
         */
        stateType getState() const;

        /**
         * @brief Gets the current Tetriminos.
         * 
         * @return The current Tetriminos.
         */
        Tetriminos getTetriminos();

        /**
         * @brief Gets the speed of the game.
         * 
         * @return The speed of the game.
         */
        float getSpeed() const;

        /**
         * @brief Gets the player's combo count.
         * 
         * @return The player's combo count.
         */
        int getCombo() { return player.combo; }

        /**
         * @brief Gets the player's score.
         * 
         * @return The player's score.
         */
        int getScore() { return player.score; }

        /**
         * @brief Gets the targeted player for a spell.
         * 
         * @return The targeted player ID.
         */
        int getTargetedPlayerSpell() { return targetedPlayerSpell; }

        /**
         * @brief Gets the number of cleared lines.
         * 
         * @return The number of cleared lines.
         */
        int getClearedLines() { return clearedLines; }

        // Setters

        /**
         * @brief Sets the state of the game.
         * 
         * @param newState The new state to set.
         */
        void setState(int newState);

        /**
         * @brief Sets the current Tetriminos.
         * 
         * @param newTetriminos The new Tetriminos to set.
         */
        void setTetriminos(const Tetriminos& newTetriminos);

        /**
         * @brief Sets the speed of the game.
         * 
         * @param amount The new speed to set.
         */
        void setSpeed(float amount);

        /**
         * @brief Sets the player's combo count.
         * 
         * @param newCombo The new combo count to set.
         */
        void setCombo(int newCombo) { player.combo = newCombo; }

        /**
         * @brief Sets the player's score.
         * 
         * @param newScore The new score to set.
         */
        void setScore(int newScore) { player.score = newScore; }

        /**
         * @brief Sets the targeted player for a spell.
         * 
         * @param newTargetedPlayerSpell The new targeted player ID to set.
         */
        void setTargetedPlayerSpell(int newTargetedPlayerSpell) { targetedPlayerSpell = newTargetedPlayerSpell; }

        /**
         * @brief Sets the number of cleared lines.
         * 
         * @param newClearedLines The new number of cleared lines to set.
         */
        void setClearedLines(int newClearedLines) { clearedLines = newClearedLines; }
};