#pragma once
#include "game.hpp"
#include "classicGame.hpp"
#include <SFML/Network.hpp>
#include <vector> 
#include <thread>
#include <random>

/**
 * @class RoyalCompetitionGame
 * @brief Represents a competitive game mode with additional powers and maluses.
 * 
 * This class extends the `ClassicGame` class by introducing new mechanics such as 
 * temporary speed adjustments, control inversion, and piece transformations.
 */
class RoyalCompetitionGame : public ClassicGame {
    private:
        int blocksToInvertControls = 0; /**< Number of blocks for which controls are inverted. */
        int blocksToBlockControls = 0; /**< Number of blocks for which controls are blocked. */
        int blocksToTransform = 0; /**< Number of blocks to transform. */
        float originalSpeed; /**< The original speed of the game. */
        float temporarySpeed; /**< The temporary speed of the game. */
        int temporarySpeedDuration; /**< Duration of the temporary speed effect. */
        const int ENERGYFORPower = 100; /**< Energy required to execute a power. */
        const int MAXENERGY = 500; /**< Maximum energy a player can accumulate. */
        int flashed = 0; /**< Counter for the "flashed" state. */

    public:
        /**
         * @brief Constructs a RoyalCompetitionGame object.
         */
        RoyalCompetitionGame();

        /**
         * @brief Destructor for the RoyalCompetitionGame class.
         */
        ~RoyalCompetitionGame();

        /**
         * @brief Generates a new Tetrimino piece.
         */
        void generateNewTetrimino() override;

        /**
         * @brief Computes the score based on the number of lines broken.
         * 
         * @param numberLinesBreak The number of lines broken.
         */
        void computingScore(int numberLinesBreak) override;

        /**
         * @brief Handles user actions such as input commands.
         * 
         * @param input The user input.
         */
        void userAction(int input) override;

        /**
         * @brief Refreshes the game grid.
         */
        void refreshGrid() override;

        /**
         * @brief Executes a power based on the specified type.
         * 
         * @param type The type of power to execute.
         */
        void executePower(Power type) override;

        /**
         * @brief Strikes lightning as a malus effect.
         */
        void strikeLightning();

        /**
         * @brief Transforms the next pieces into a different type.
         * 
         * @param numberOfPieces The number of pieces to transform (default is 3).
         */
        void transformNextPieces(int numberOfPieces = 3);

        /**
         * @brief Inverts controls for the next blocks.
         * 
         * @param numberOfPieces The number of blocks for which controls are inverted (default is 10).
         */
        void invertControlsForNextBlocks(int numberOfPieces = 10);

        /**
         * @brief Blocks controls for the next blocks.
         * 
         * @param numberOfPieces The number of blocks for which controls are blocked (default is 10).
         */
        void blockControlsForNextBlocks(int numberOfPieces = 10);

        /**
         * @brief Adjusts the game speed temporarily.
         * 
         * @param factor The factor by which to adjust the speed.
         * @param duration The duration of the speed adjustment.
         */
        void adjustSpeedTemporarily(float factor, int duration);

        // Getters
        /**
         * @brief Gets the number of blocks to transform.
         * 
         * @return The number of blocks to transform.
         */
        int getBlocksToTransform() { return blocksToTransform; }

        /**
         * @brief Gets the number of blocks for which controls are inverted.
         * 
         * @return The number of blocks with inverted controls.
         */
        int getBlocksToInvertControls() { return blocksToInvertControls; }

        /**
         * @brief Gets the number of blocks for which controls are blocked.
         * 
         * @return The number of blocks with blocked controls.
         */
        int getBlocksToBlockControls() { return blocksToBlockControls; }

        /**
         * @brief Gets the original speed of the game.
         * 
         * @return The original speed.
         */
        float getOriginalSpeed() { return originalSpeed; }

        /**
         * @brief Gets the temporary speed of the game.
         * 
         * @return The temporary speed.
         */
        float getTemporarySpeed() { return temporarySpeed; }

        /**
         * @brief Gets the duration of the temporary speed effect.
         * 
         * @return The duration of the temporary speed effect.
         */
        float getTemporarySpeedDuration() { return temporarySpeedDuration; }

        /**
         * @brief Checks if the game is in a "flashed" state.
         * 
         * @return True if flashed, false otherwise.
         */
        bool isFlashed() { Logger::add("Royal", flashed); return flashed > 0; }

        // Setters
        /**
         * @brief Sets the number of blocks to transform.
         * 
         * @param newBlocksToTransform The new number of blocks to transform.
         */
        void setBlocksToTransform(int newBlocksToTransform) { blocksToTransform = newBlocksToTransform; }

        /**
         * @brief Sets the number of blocks for which controls are inverted.
         * 
         * @param newBlocksToInvertControls The new number of blocks with inverted controls.
         */
        void setBlocksToInvertControls(int newBlocksToInvertControls) { blocksToInvertControls = newBlocksToInvertControls; }

        /**
         * @brief Sets the number of blocks for which controls are blocked.
         * 
         * @param newBlocksToBlockControls The new number of blocks with blocked controls.
         */
        void setBlocksToBlockControls(int newBlocksToBlockControls) { blocksToBlockControls = newBlocksToBlockControls; }

        /**
         * @brief Sets the original speed of the game.
         * 
         * @param newOriginalSpeed The new original speed.
         */
        void setOriginalSpeed(float newOriginalSpeed) { originalSpeed = newOriginalSpeed; }

        /**
         * @brief Sets the temporary speed of the game.
         * 
         * @param newTemporarySpeed The new temporary speed.
         */
        void setTemporarySpeed(float newTemporarySpeed) { temporarySpeed = newTemporarySpeed; }

        /**
         * @brief Sets the duration of the temporary speed effect.
         * 
         * @param newTemporarySpeedDuration The new duration of the temporary speed effect.
         */
        void setTemporarySpeedDuration(float newTemporarySpeedDuration) { temporarySpeedDuration = newTemporarySpeedDuration; }

        /**
         * @brief Increases the "flashed" state counter.
         */
        void increaseFlashed() { flashed += 5; }

        /**
         * @brief Decreases the "flashed" state counter.
         */
        void decreaseFlashed() { flashed -= 1; }
};