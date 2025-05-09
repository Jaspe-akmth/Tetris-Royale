#pragma once

/**
 * @enum Power
 * @brief Represents various powers or abilities that can be used in the game.
 * 
 * Each power has a specific effect on the game, such as modifying the grid, 
 * altering controls, or changing the game speed.
 */
enum class Power {
    NONE, /**< No power is applied. */
    ADD_1_ROW = 2, /**< Adds one row to the opponent's grid. */
    ADD_2_ROW, /**< Adds two rows to the opponent's grid. */
    ADD_4_ROW, /**< Adds four rows to the opponent's grid. */
    ADD_ROW, /**< Adds a row to the opponent's grid (general case). */
    INVERT_CTRL, /**< Inverts the player's controls. */
    BLOCK_CTRL, /**< Blocks the player's controls. */
    INCR_SPEED, /**< Increases the game speed. */
    LIGHTNING, /**< Activates a lightning effect. */
    FLASH, /**< Activates a flash effect. */
    TRANSFORM_PIECES, /**< Transforms the player's pieces. */
    DECR_SPEED /**< Decreases the game speed. */
};
