#pragma once

#include <string>
#include "point.hpp"

/**
 * @class Cell
 * @brief Represents a cell in a grid or board, with properties such as position, color, and whether it contains a piece.
 */
class Cell { 
    private:
        /**
         * @brief The position of the cell on the grid or board.
         */
        Point pos;

        /**
         * @brief The color of the cell.
         */
        std::string color;

        /**
         * @brief Indicates whether the cell contains a piece.
         */
        bool isPiece;

        /**
         * @brief The size of the cell.
         */
        int size;

    public:
        /**
         * @brief Constructs a Cell object with the specified properties.
         * 
         * @param pos The position of the cell.
         * @param color The color of the cell.
         * @param isPiece Whether the cell contains a piece.
         * @param size The size of the cell.
         */
        Cell(Point pos, const std::string& color, bool isPiece, int size);

        /**
         * @brief Gets the color of the cell.
         * 
         * @return The color of the cell as a string.
         */
        std::string getColor() const;

        /**
         * @brief Checks if the cell contains a piece.
         * 
         * @return True if the cell contains a piece, false otherwise.
         */
        bool getIsPiece() const;

        /**
         * @brief Gets the position of the cell.
         * 
         * @return The position of the cell as a Point object.
         */
        Point getPos() const;

        /**
         * @brief Sets a new color for the cell.
         * 
         * @param newColor The new color to set.
         */
        void setColor(const std::string& newColor);

        /**
         * @brief Sets a new position for the cell.
         * 
         * @param newPos The new position to set.
         */
        void setPos(Point newPos);

        /**
         * @brief Sets whether the cell contains a piece.
         * 
         * @param newIsPiece The new value indicating if the cell contains a piece.
         */
        void setIsPiece(bool newIsPiece);

        /**
         * @brief Toggles the `isPiece` property of the cell.
         * 
         * If the cell currently contains a piece, this method will set `isPiece` to false, and vice versa.
         */
        void switchIsPiece();

        /**
         * @brief Serializes the Cell object into an SFML packet.
         * 
         * @param packet The packet to serialize the object into.
         * @param obj The Cell object to serialize.
         * @return The modified packet.
         */
        friend sf::Packet& operator<<(sf::Packet& packet, Cell& obj) {
            packet << obj.pos << obj.color << obj.isPiece;
            return packet;
        }

        /**
         * @brief Deserializes a Cell object from an SFML packet.
         * 
         * @param packet The packet to deserialize the object from.
         * @param obj The Cell object to populate with deserialized data.
         * @return The modified packet.
         */
        friend sf::Packet& operator>>(sf::Packet& packet, Cell& obj) {
            packet >> obj.pos >> obj.color >> obj.isPiece;
            return packet;
        }
};