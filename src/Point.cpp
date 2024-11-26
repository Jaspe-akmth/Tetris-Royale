#include "Point.hpp"
#include <string>

using namespace std;

void Point::display() const {
        // cout << "Point(" << x << ", " << y << ")" << endl;
    }

Point& Point::operator+=(const Point& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

Point Point::operator+(const Point& other) const {
    Point result = *this;
        result += other;
    return result;
}

Point& Point::operator-=(const Point& other) {
    x -= other.x;
    y -= other.y;
    return *this;
}

Point Point::operator-(const Point& other) const {
    Point result = *this;
    result -= other;       
    return result;         
}

bool Point::operator==(const Point& toCompare) const {
    return toCompare.x == x && toCompare.y == y;
}

bool Point::operator!=(const Point& toCompare) const {
    return !(*this == toCompare);
}

int Point::operator<=>(const Point& toCompare) const{
    if(y > toCompare.y) return 1;
    if(y < toCompare.y) return -1;
    if(y == toCompare.y){
        if(x > toCompare.x) return 1;
        if(x < toCompare.x) return -1;
        if(x == toCompare.x) return 0;
    }
}