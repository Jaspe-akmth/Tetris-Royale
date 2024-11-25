#pragma once

#include <iostream>
#include <string>
#include <tuple>

struct Point {
    int x;
    int y;
    void display() const;
    Point(int x, int y):x(x),y(y){};   
};
