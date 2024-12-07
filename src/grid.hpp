#pragma once
#include <vector>
#include <string>
#include <algorithm>

#include "point.hpp"
#include "cell.hpp"
#include "tetriminos.hpp"

class Grid {
    
    int gridWidthSize;
    int gridHeightSize;
    std::vector<std::vector<Cell>> grid;

public:
    Grid();
    void setIsPiece(std::vector<Point> positions, bool isPiece, string color = "black");
    void dropPiece(vector<Point>& object);
    bool checkYMove(vector<Point>& actualPos);
    bool checkXMove(vector<Point>& actualPos, int direction);
    void correctXMove(vector<Point>& nextPos) const;
    int clearLine();
    int getWidth() const;
    int getHeight() const;
    std::vector<std::vector<Cell>> getGrid() const;
    std::vector<Cell>& operator[](size_t index);
    friend std::ostream& operator<<(std::ostream& os, Grid obj);
};


