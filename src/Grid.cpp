#include "Grid.hpp"
using namespace std;

string EMPTY_CASE_COLOR = "WHITE";

Grid::Grid() : gridWidthSize(10), gridHeightSize(20) {
    for (int y = 0; y < gridHeightSize; y++) {
        vector<Cell> row;
        for (int x = 0; x < gridWidthSize; x++) {
            // if(x == 5 && y == 3){
            //     row.push_back(Cell{Point{x, y}, "blue", true, 1});
            // }else{
            //     row.push_back(Cell{Point{x, y}, "blue", false, 1});
            // }
            row.push_back(Cell{Point{x, y}, "blue", false, 1});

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

void Grid::dropPiece(vector<Point>& object) {
    vector<Point> toCheck;
    for(Point elem:object){
        toCheck.push_back(Point(elem.x, elem.y+1));
    }

    for(size_t i = 0; i < toCheck.size(); i++){
        if(find(object.begin(), object.end(), toCheck[i]) != object.end()){
            toCheck.erase(toCheck.begin() + i);
            i--;
        }

    }
    if(checkDropPiece(toCheck)){
        for(Point& pos:object){

            grid[pos.y][pos.x].setIsPiece(false);
            pos.y += 1;
        };
        vector<Point> temp = object;
        std::sort(temp.begin(), temp.end(), std::greater<Point>());
        for(Point pos:temp)
            grid[pos.y][pos.x].setIsPiece(true);
    }
}

bool Grid::checkDropPiece(vector<Point> nextPos) const {
    for(Point pos:nextPos){
        if(pos.y >= gridHeightSize) return false;
        if(grid[pos.y][pos.x].getIsPiece()){
            return false;
        }
    }
    return true;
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


void Grid::insertTetriminos(Tetriminos& tetriminos) {
    for(Point elem:tetriminos.getForm()){ 
        grid[elem.y][elem.x].setIsPiece(true);
    }
}

int Grid::getWidth() const {
    return gridWidthSize;
}

int Grid::getHeight() const {
    return gridHeightSize;
}

std::vector<std::vector<Cell>>& Grid::getGrid(){
    return grid;
}
