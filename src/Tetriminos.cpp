#include <iostream>
#include <vector>
#include "Cell.hpp"
#include "Point.hpp"
#include "Tetriminos.hpp"
using namespace std;

Tetriminos::Tetriminos(TetriminoType type, const vector<vector<Cell>>& form, const Point& pos) 
    : type(type), form(form), pos(pos) {}

void Tetriminos::setPosition(int x, int y) {
    pos.setX(x);
    pos.setY(y);
}

void Tetriminos::rotate() {
   
}

vector<vector<Cell>> Tetriminos::getForm() const {
    return form;
}

Point Tetriminos::getPosition() const {
    return pos;
}
TetriminoType Tetriminos::getType() const {
    return type;
}
