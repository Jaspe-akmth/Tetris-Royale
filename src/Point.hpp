#pragma once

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
    int operator<=>(const Point& toCompare) const;
};
