#pragma once

#include <vector>
#include <string>
#include <algorithm>
#include <SFML/Network.hpp>

#include "point.hpp"
#include "cell.hpp"
#include "tetriminos.hpp"

/**
 * @class Grid
 * @brief Represents the game grid, which contains cells and manages game mechanics like piece movement and line clearing.
 */
class Grid {
    private:
        int gridWidthSize; /**< The width of the grid. */
        int gridHeightSize; /**< The height of the grid. */
        std::vector<std::vector<Cell>> grid; /**< A 2D vector representing the grid of cells. */

    public:
        /**
         * @brief Default constructor for the Grid class.
         */
        Grid();

        /**
         * @brief Constructs a Grid object with a specified color for all cells.
         * 
         * @param color The color to initialize the grid cells with.
         */
        Grid(const std::string& color);

        /**
         * @brief Drops a piece onto the grid.
         * 
         * @param object A vector of points representing the piece's position.
         */
        void dropPiece(std::vector<Point>& object);

        /**
         * @brief Checks if a piece can move vertically.
         * 
         * @param actualPos The current position of the piece.
         * @return True if the piece can move down, false otherwise.
         */
        bool checkYMove(std::vector<Point>& actualPos);

        /**
         * @brief Moves a piece horizontally.
         * 
         * @param tetrimino The Tetriminos object to move.
         * @param direction The direction to move (-1 for left, 1 for right).
         */
        void xMove(Tetriminos& tetrimino, int direction);

        /**
         * @brief Corrects the horizontal position of a piece if it goes out of bounds.
         * 
         * @param nextPos The next position of the piece.
         */
        void correctXMove(std::vector<Point>& nextPos) const;

        /**
         * @brief Clears completed lines from the grid.
         * 
         * @return The number of lines cleared.
         */
        int clearLine();

        /**
         * @brief Gets the width of the grid.
         * 
         * @return The width of the grid.
         */
        int getWidth() const;

        /**
         * @brief Gets the height of the grid.
         * 
         * @return The height of the grid.
         */
        int getHeight() const;

        /**
         * @brief Gets the grid as a 2D vector of cells.
         * 
         * @return The grid.
         */
        std::vector<std::vector<Cell>> getGrid();

        /**
         * @brief Sets whether specific cells contain a piece.
         * 
         * @param positions A vector of points representing the cells to update.
         * @param isPiece True if the cells should contain a piece, false otherwise.
         * @param color The color to set for the cells (default is "white").
         */
        void setIsPiece(std::vector<Point> positions, bool isPiece, const std::string& color = "white");

        /**
         * @brief Overloads the subscript operator for accessing rows of the grid.
         * 
         * @param index The index of the row to access.
         * @return A reference to the row of cells.
         */
        std::vector<Cell>& operator[](size_t index);

        /**
         * @brief Overloads the subscript operator for accessing rows of the grid (const version).
         * 
         * @param index The index of the row to access.
         * @return A const reference to the row of cells.
         */
        const std::vector<Cell>& operator[](size_t index) const;

        /**
         * @brief Overloads the stream insertion operator for printing the grid.
         * 
         * @param os The output stream.
         * @param obj The Grid object to print.
         * @return The modified output stream.
         */
        friend std::ostream& operator<<(std::ostream& os, Grid obj);

        /**
         * @brief Serializes the Grid object into an SFML packet.
         * 
         * @param packet The packet to serialize the object into.
         * @param obj The Grid object to serialize.
         * @return The modified packet.
         */
        friend sf::Packet& operator<<(sf::Packet& packet, Grid& obj) {
            for (size_t i = 0; i < obj.grid.size(); i++) {
                for (size_t j = 0; j < obj.grid[i].size(); j++) {
                    packet << obj.grid[i][j];
                }
            }
            return packet;
        }

        /**
         * @brief Deserializes a Grid object from an SFML packet.
         * 
         * @param packet The packet to deserialize the object from.
         * @param obj The Grid object to populate with deserialized data.
         * @return The modified packet.
         */
        friend sf::Packet& operator>>(sf::Packet& packet, Grid& obj) {
            for (size_t i = 0; i < obj.grid.size(); i++) {
                for (size_t j = 0; j < obj.grid[i].size(); j++) {
                    packet >> obj.grid[i][j];
                }
            }
            return packet;
        }
};