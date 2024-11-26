#pragma once

#include <iostream>
#include <string>
#include <tuple>

struct Point {
    int x;
    int y;
    void display() const;
    Point(int x, int y):x(x),y(y){};
    Point& operator+=(const Point& other);
    Point operator+(const Point& other) const;
    Point& operator-=(const Point& other);
    Point operator-(const Point& other) const;
    bool operator==(const Point& toCompare)const;
    bool operator!=(const Point& toCompare)const;
    int operator<=>(const Point& toCompare) const;
};
