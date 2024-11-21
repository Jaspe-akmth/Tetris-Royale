#ifndef GRID_HPP
#define GRID_HPP

#include <vector>
#include "Point.hpp"
#include "Cell.hpp"
#include "Tetriminos.hpp"

class Grid {
    int gridWidthSize;
    int gridHeightSize;
    std::vector<std::vector<Cell>> grid;
    std::vector<Tetriminos> listPiece;

public:
    Grid();
    void insertTetriminos(const Tetriminos& tetriminos);
    void drawTerminal();
    void dropPiece();
    void clearLine();
    void testRotation();
    
};

#endif 
