#include "Grid.hpp"
using namespace std;

string EMPTY_CASE_COLOR = "WHITE";

Grid::Grid() : gridWidthSize(10), gridHeightSize(20) {
    for (int y = 0; y < gridHeightSize; y++) {
        vector<Cell> row;
        for (int x = 0; x < gridWidthSize; x++) {
            if(x == 5 && y == 3){
                row.push_back(Cell{Point{x, y}, "blue", true, 1});
            }else{
                row.push_back(Cell{Point{x, y}, "blue", false, 1});
            }
        }
        grid.push_back(row);
    }
}

void Grid::drawTerminal()  {
    // for (int y = 0; y < gridHeightSize; y++) {
    //     for (int x = 0; x < gridWidthSize; x++) {
    //         bool isPiece = false;
    //         for (const auto& piece : listPiece) {
    //             for (const auto& row : piece.getForm()) {
    //                 for (const auto& cell : row) {
    //                     if (cell.getPos().x == x && cell.getPos().y == y && cell.getIsPiece()) {
    //                         isPiece = true;
    //                         break;
    //                     }
    //                 }
    //                 if (isPiece) break;
    //             }
    //             if (isPiece) break;
    //         }
    //         cout << (isPiece ? 'X' : '.');
    //     }
    //     cout << endl;
    // }
}

void Grid::dropPiece() {
    for(int y = gridHeightSize-2; y > 0; y--){
        for(int x = gridWidthSize - 1; x > 0; x--){
            if(grid[y][x].getIsPiece()){
                if(grid[y+1][x].getIsPiece() || // Down
                grid[y][x-1].getIsPiece() || // Left
                grid[y][x+1].getIsPiece() || // Right
                grid[y-1][x].getIsPiece()){   // Up
                }
                else{
                    grid[y][x].switchIsPiece();
                    grid[y+1][x].switchIsPiece();
                }
            }
        }
    }
}


void Grid::clearLine() {
    for (int y = 0; y < gridHeightSize; y++) {
        bool isFullLine = true;
        for (int x = 0; x < gridWidthSize; x++) {
            if (!grid[y][x].getIsPiece()) {
                isFullLine = false;
                break;
            }
        }
        if (isFullLine) {
            for (int yy = y; yy > 0; yy--) {
                for (int xx = 0; xx < gridWidthSize; xx++) {
                    grid[yy][xx] = grid[yy-1][xx];
                }
            }
            for (int xx = 0; xx < gridWidthSize; xx++) {
                grid[0][xx] = Cell{Point{xx, 0}, EMPTY_CASE_COLOR, false, 1};
            }
        }
    }
}


void Grid::insertTetriminos(const Tetriminos& tetriminos) {
    int startX = (gridWidthSize - tetriminos.getWidth()) / 2;
    int startY = 0;
    for (int row = 0; row < tetriminos.getHeight(); row++) {
        for (int col = 0; col < tetriminos.getWidth(); col++) {
            const Cell& cell = tetriminos.getForm()[row][col];
            if (cell.getIsPiece()) {
                int x = startX + col;
                int y = startY + row;
                grid[y][x] = cell;
            }
        }
    }
}

int Grid::getWidth() const {
    return gridWidthSize;
}

int Grid::getHeight() const {
    return gridHeightSize;
}



std::vector<std::vector<Cell>>& Grid::getGrid() const {
    return grid;
}
