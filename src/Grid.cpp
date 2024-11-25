#include "Grid.hpp"
#include <string> // TEST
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
                    mvwaddstr(stdscr, 26, 10, "Dans le IF");
                }
                else{
                    grid[y][x].setPos(Point(x, y+1));
                    mvwaddstr(stdscr, 30, 10, "Dans le ELSE");
                    grid[y][x].getPos().display();
                }
            }
        }
    }
}


void Grid::clearLine() {
    // Implémentation de clearLine
}


void Grid::insertTetriminos(const Tetriminos& tetriminos) {
   
}

int Grid::getWidth(){
    return gridWidthSize;
}

int Grid::getHeight(){
    return gridHeightSize;
}



std::vector<std::vector<Cell>>& Grid::getGrid(){
    return grid;
}
