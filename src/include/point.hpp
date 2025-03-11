#pragma once

#include<SFML/Network.hpp>
#include <iostream>

#include "logger.hpp"

struct Point {
    
    int x;
    int y;
    
    Point(int x, int y):x(x),y(y){};
    
    Point& operator+=(const Point& other);
    Point operator+(const Point& other) const;
    Point& operator-=(const Point& other);
    Point operator-(const Point& other) const;
    bool operator==(const Point& toCompare)const;
    bool operator!=(const Point& toCompare)const;
    //int operator<=>(const Point& toCompare) const;
    friend std::ostream& operator<<(std::ostream& os, const Point& obj);
    friend sf::Packet& operator<<(sf::Packet& packet, Point& obj){
        packet << obj.x << obj.y;
        return packet;
    }
    friend sf::Packet& operator>>(sf::Packet& packet, Point& obj){
        packet >> obj.x >> obj.y;
        return packet;
    }

};