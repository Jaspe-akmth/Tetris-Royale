#include "../include/point.hpp"

Point& Point::operator+=(const Point& other) {
    x += other.x;
    y += other.y;
    return *this;
}

// Point Point::operator+(const Point& other) const {
//     Point result = *this;
//     result += other;
//     return result;
// }

Point& Point::operator-=(const Point& other) {
    x -= other.x;
    y -= other.y;
    return *this;
}

// Point Point::operator-(const Point& other) const {
//     Point result = *this;
//     result -= other;       
//     return result;         
// }

bool Point::operator==(const Point& toCompare) const {
    return toCompare.x == x && toCompare.y == y;
}

bool Point::operator!=(const Point& toCompare) const {
    return !(*this == toCompare);
}

std::ostream& operator<<(std::ostream& os, const Point& obj){
    os << "y: " << obj.y << " x: " << obj.x << std::endl;
    return os;
}
