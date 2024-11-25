#include "Point.hpp"
#include <ncursesw/curses.h> //TEST
#include <string>

using namespace std;

void Point::display() const {
        // cout << "Point(" << x << ", " << y << ")" << endl;
        mvwaddstr(stdscr, 1, 10, (std::to_string(x) + ", " + std::to_string(y)).c_str());
    }