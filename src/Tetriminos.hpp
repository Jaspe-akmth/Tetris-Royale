#ifndef TETRIMINOS_HPP
#define TETRIMINOS_HPP

#include <vector>
#include "Cell.hpp"
#include "Point.hpp"

enum class TetriminoType { I, O, T, S, Z, L, J };

class Tetriminos {
    vector<vector<Cell>> form;
    Point pos;
    TetriminoType type;

public:
    Tetriminos(TetriminoType type, const vector<vector<Cell>>& form, const Point& pos);
    void setPosition(int x, int y);
    void rotate();
    vector<vector<Cell>> getForm() const;
    Point getPosition() const;
    TetriminoType getType() const;

};

#endif 
