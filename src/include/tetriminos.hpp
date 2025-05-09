#pragma once

#include <vector>

#include "cell.hpp"
#include "point.hpp"

/**
 * @enum TetriminoType
 * @brief Represents the different types of Tetrimino shapes.
 */
enum class TetriminoType { I, O, T, S, Z, L, J, Single };

/**
 * @class Tetriminos
 * @brief Represents a Tetrimino piece in the game.
 * 
 * This class provides functionality for managing Tetrimino shapes, including rotation,
 * validation, and retrieving their properties such as form, position, and color.
 */
class Tetriminos {
    private:
        TetriminoType type; /**< The type of the Tetrimino. */
        std::vector<Point> form; /**< The points representing the shape of the Tetrimino. */
        std::string color; /**< The color of the Tetrimino. */

    public:
        /**
         * @brief Default constructor for the Tetriminos class.
         */
        Tetriminos();

        /**
         * @brief Constructs a Tetrimino with a specific type and position.
         * 
         * @param type The type of the Tetrimino.
         * @param pos The initial position of the Tetrimino.
         */
        Tetriminos(TetriminoType type, Point pos);

        /**
         * @brief Rotates the Tetrimino.
         * 
         * @param antiClockwise If true, rotates the Tetrimino counterclockwise. Defaults to false (clockwise).
         * @return A new Tetrimino object representing the rotated shape.
         */
        Tetriminos rotate(bool antiClockwise = false);

        /**
         * @brief Checks if the Tetrimino is in a valid state.
         * 
         * @return True if the Tetrimino is valid, false otherwise.
         */
        bool isValid();

        /**
         * @brief Gets the form (shape) of the Tetrimino.
         * 
         * @return A reference to the vector of points representing the Tetrimino's shape.
         */
        std::vector<Point>& getForm();

        /**
         * @brief Gets the width of the Tetrimino.
         * 
         * @return The width of the Tetrimino.
         */
        int getWidth() const;

        /**
         * @brief Gets the height of the Tetrimino.
         * 
         * @return The height of the Tetrimino.
         */
        int getHeight() const;

        /**
         * @brief Sets a new form (shape) for the Tetrimino.
         * 
         * @param newForm The new vector of points representing the Tetrimino's shape.
         */
        void setForm(std::vector<Point> newForm);

        /**
         * @brief Gets the color of the Tetrimino.
         * 
         * @return The color of the Tetrimino as a string.
         */
        std::string getColor() const;

        /**
         * @brief Sets the Tetrimino to an invalid state.
         */
        void setInvalid();

        /**
         * @brief Outputs the Tetrimino to a stream.
         * 
         * @param os The output stream.
         * @param obj The Tetrimino object to output.
         * @return The modified output stream.
         */
        friend std::ostream& operator<<(std::ostream& os, Tetriminos obj);
};