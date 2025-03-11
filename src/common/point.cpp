#include "../include/point.hpp"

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

// int Point::operator<=>(const Point &toCompare) const{
//     if(y > toCompare.y) {return 1;}
//     else if(y < toCompare.y) {return -1;}
//     else { // y == toCompare.y
//         if(x > toCompare.x) {return 1;}
//         else if(x < toCompare.x) {return -1;}
//         else {return 0;} // x == toCompare.x
//     }
// }
std::ostream& operator<<(std::ostream& os, const Point& obj){
    os << "y: " << obj.y << " x: " << obj.x << std::endl;
    return os;
}