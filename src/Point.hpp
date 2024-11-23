#pragma once

#include <iostream>
#include <string>
#include <tuple>

class Point {
    int x;
    int y;

public:
    
    Point(int x, int y) : x(x), y(y) {}

    int getX() const ;
    int getY() const;

    void setX(int x) ;
    void setY(int y) ;
    void display() const ;
   
};
