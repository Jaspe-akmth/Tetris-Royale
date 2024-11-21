#include <iostream>
#include <vector>
#include <string>
#include "Point.hpp"
#include "Cell.hpp"
#include "Tetriminos.hpp"
#include "Grid.hpp"
using namespace std;

string EMPTY_CASE_COLOR = "WHITE";

Grid::Grid() : gridWidthSize(10), gridHeightSize(20) {
    for (int y = 0; y < gridHeightSize; y++) {
        vector<Cell> row;
        for (int x = 0; x < gridWidthSize; x++) {
            row.push_back(Cell{Point{x, y}, "blue", false, 1});
        }
        grid.push_back(row);
    }
}

void Grid::drawTerminal()  {
    for (int y = 0; y < gridHeightSize; y++) {
        for (int x = 0; x < gridWidthSize; x++) {
            bool isPiece = false;
            for (const auto& piece : listPiece) {
                for (const auto& row : piece.getForm()) {
                    for (const auto& cell : row) {
                        if (cell.getPos().getX() == x && cell.getPos().getY() == y && cell.getIsPiece()) {
                            isPiece = true;
                            break;
                        }
                    }
                    if (isPiece) break;
                }
                if (isPiece) break;
            }
            cout << (isPiece ? 'X' : '.');
        }
        cout << endl;
    }
}

void Grid::dropPiece() {
    // Implémentation de dropPiece
}

void Grid::clearLine() {
    // Implémentation de clearLine
}


void Grid::insertTetriminos(const Tetriminos& tetriminos) {
   
}

void Grid::testRotation() {
    if (!listPiece.empty()) {
        cout << "Before rotation:" << endl;
        drawTerminal();
       
        cout << "After rotation:" << endl;
        drawTerminal();
    }
}
