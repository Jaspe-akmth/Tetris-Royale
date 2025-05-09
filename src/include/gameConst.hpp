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
    INVERT_CTRL = 1, /**< Inverts the player's controls. */
    BLOCK_CTRL = 0, /**< Blocks the player's controls. */
    INCR_SPEED = 3, /**< Increases the game speed. */
    LIGHTNING = 4, /**< Activates a lightning effect. */
    FLASH = 5, /**< Activates a flash effect. */
    TRANSFORM_PIECES = 6, /**< Transforms the player's pieces. */
    DECR_SPEED = 7 /**< Decreases the game speed. */
};