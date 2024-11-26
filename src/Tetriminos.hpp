#pragma once

#include <iostream>
#include <vector>

#include "Cell.hpp"
#include "Point.hpp"


enum class TetriminoType { I, O, T, S, Z, L, J };

class Tetriminos {
    TetriminoType type;
    vector<Point> form;

public:
    Tetriminos();
    Tetriminos(TetriminoType type, Point pos);
    void setPosition(int x, int y);
    void rotate();
    vector<Point> getForm() const;
    Point getPosition() const;
    TetriminoType getType() const;
    int getWidth() const;
    int getHeight() const;

};


