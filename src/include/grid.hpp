#pragma once

#include <vector>
#include <string>
#include <algorithm>

#include "point.hpp"
#include "cell.hpp"
#include "tetriminos.hpp"
//#include "game.hpp"

class Grid {
        int gridWidthSize;
        int gridHeightSize;
        std::vector<std::vector<Cell>> grid;

    public:
        Grid();
        Grid(const std::string& color) ;
        //Grid(int height, int width, const Cell& defaultCell);

        void dropPiece(std::vector<Point>& object);
        bool checkYMove(std::vector<Point>& actualPos);
        bool checkXMove(std::vector<Point>& actualPos, int direction);
        void correctXMove(std::vector<Point>& nextPos) const;
        int clearLine();
        
        int getWidth() const;
        int getHeight() const;
        std::vector<std::vector<Cell>> getGrid() const;
        
        void setIsPiece(std::vector<Point> positions, bool isPiece, const std::string& color = "white");
        
        std::vector<Cell>& operator[](size_t index);
        friend std::ostream& operator<<(std::ostream& os, Grid obj);
};
