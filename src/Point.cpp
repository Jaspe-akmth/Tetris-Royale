#include <iostream>
#include <string>
#include <tuple>
#include "Point.hpp"

using namespace std;

void Point::display() const {
        cout << "Point(" << x << ", " << y << ")" << endl;
    }
 void Point::setX(int x) {x = x; }
 void Point::setY(int y) { y = y; }
 int Point::getX() const { return x; }
 int Point::getY() const { return y; }