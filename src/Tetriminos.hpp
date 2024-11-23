#pragma once

#include <iostream>
#include <vector>

#include "Cell.hpp"
#include "Point.hpp"


enum class TetriminoType { I, O, T, S, Z, L, J };

class Tetriminos {
    TetriminoType type;
    vector<vector<Cell>> form;
    Point pos;

public:
    Tetriminos(TetriminoType type, const vector<vector<Cell>>& form, const Point& pos);
    void setPosition(int x, int y);
    void rotate();
    vector<vector<Cell>> getForm() const;
    Point getPosition() const;
    TetriminoType getType() const;

};


