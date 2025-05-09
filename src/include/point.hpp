#pragma once

#include <SFML/Network.hpp>
#include <iostream>
#include "logger.hpp"

/**
 * @struct Point
 * @brief Represents a 2D point with x and y coordinates.
 * 
 * This struct provides basic operations for manipulating points, such as addition,
 * subtraction, and comparison. It also supports serialization for networking.
 */
struct Point {
    int y; /**< The y-coordinate of the point. */
    int x; /**< The x-coordinate of the point. */

    /**
     * @brief Constructs a Point object with the specified coordinates.
     * 
     * @param y The y-coordinate of the point.
     * @param x The x-coordinate of the point.
     */
    Point(int y, int x) : y(y), x(x) {}

    /**
     * @brief Adds another point to this point.
     * 
     * @param other The point to add.
     * @return A reference to this point after addition.
     */
    Point& operator+=(const Point& other);

    /**
     * @brief Adds two points and returns the result.
     * 
     * @param other The point to add.
     * @return A new point representing the sum.
     */
    Point operator+(const Point& other) const;

    /**
     * @brief Subtracts another point from this point.
     * 
     * @param other The point to subtract.
     * @return A reference to this point after subtraction.
     */
    Point& operator-=(const Point& other);

    /**
     * @brief Subtracts two points and returns the result.
     * 
     * @param other The point to subtract.
     * @return A new point representing the difference.
     */
    Point operator-(const Point& other) const;

    /**
     * @brief Compares two points for equality.
     * 
     * @param toCompare The point to compare with.
     * @return True if the points are equal, false otherwise.
     */
    bool operator==(const Point& toCompare) const;

    /**
     * @brief Compares two points for inequality.
     * 
     * @param toCompare The point to compare with.
     * @return True if the points are not equal, false otherwise.
     */
    bool operator!=(const Point& toCompare) const;

    /**
     * @brief Outputs the point to a stream.
     * 
     * @param os The output stream.
     * @param obj The point to output.
     * @return The modified output stream.
     */
    friend std::ostream& operator<<(std::ostream& os, const Point& obj);

    /**
     * @brief Serializes the point into an SFML packet.
     * 
     * @param packet The packet to serialize into.
     * @param obj The point to serialize.
     * @return The modified packet.
     */
    friend sf::Packet& operator<<(sf::Packet& packet, Point& obj) {
        packet << obj.x << obj.y;
        return packet;
    }

    /**
     * @brief Deserializes a point from an SFML packet.
     * 
     * @param packet The packet to deserialize from.
     * @param obj The point to populate with deserialized data.
     * @return The modified packet.
     */
    friend sf::Packet& operator>>(sf::Packet& packet, Point& obj) {
        packet >> obj.x >> obj.y;
        return packet;
    }
};