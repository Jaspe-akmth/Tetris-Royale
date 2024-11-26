#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

#include "Point.hpp"
#include "Cell.hpp"
#include "Tetriminos.hpp"

class Grid {
    int gridWidthSize;
    int gridHeightSize;
    std::vector<std::vector<Cell>> grid;
    

public:
    Grid();
    void insertTetriminos(const Tetriminos& tetriminos);
    void drawTerminal();
    void dropPiece(vector<Point>& object);
    bool checkDropPiece(vector<Point> nextPos) const;
    void clearLine();
    int getWidth() const;
    int getHeight() const;
    std::vector<std::vector<Cell>> getGrid() const;
    
};


