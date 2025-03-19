#include "../include/grid.hpp"

Grid::Grid() : gridWidthSize(10), gridHeightSize(20) {
    for (int y = 0; y < gridHeightSize; y++) {
        std::vector<Cell> row;
        for (int x = 0; x < gridWidthSize; x++) {
            row.push_back(Cell{Point{y, x}, "black", false, 1});
        }
        grid.push_back(row);
    }
}
Grid::Grid(const std::string& color) : gridWidthSize(10), gridHeightSize(20) {
    for (int y = 0; y < gridHeightSize; y++) {
        std::vector<Cell> row;
        for (int x = 0; x < gridWidthSize; x++) {
            row.push_back(Cell{Point{y, x}, color, false, 1});
        }
        grid.push_back(row);
    }
}

void Grid::dropPiece(std::vector<Point>& object){
    // Optimisation : ordering
    std::vector<std::string> colors;
    for(Point& pos:object){
        grid[pos.y][pos.x].setIsPiece(false);
        colors.push_back(grid[pos.y][pos.x].getColor());
        //grid[pos.y][pos.x].setColor("black");
        pos.y++;
    };

    for(Point pos:object){
        grid[pos.y][pos.x].setIsPiece(true);
        grid[pos.y][pos.x].setColor(colors.back());
        colors.pop_back();
    }
}

bool Grid::checkYMove(std::vector<Point>& actualPos){ //TODO
    // correctXMove(actualPos); // Put the correct X
    std::vector<Point> toCheck;
    for(Point elem:actualPos){
        toCheck.push_back(Point(elem.y+1, elem.x));
    }
    // Erase the elem that we don't have to check ie: center of T
    for(size_t i = 0; i < toCheck.size(); i++){
        if(find(actualPos.begin(), actualPos.end(), toCheck[i]) != actualPos.end()){
            toCheck.erase(toCheck.begin() + i);
            i--;
        }
    }

    for(Point pos:toCheck){
        if(pos.y >= gridHeightSize) return false;
        if(grid[pos.y][pos.x].getIsPiece()){
            return false;
        }
    }
    return true;
}

void Grid::checkXMove(Tetriminos& tetrimino, int direction){ //TODO
    // correctXMove(actualPos); // Put the correct X
    std::vector<Point>& actualPos = tetrimino.getForm(); 
    std::vector<Point> toCheck;
    for(Point elem:actualPos){
        toCheck.push_back(Point(elem.y, elem.x + direction));
    }
    // Erase the elem that we don't have to check ie: center of T
    // for(size_t i = 0; i < toCheck.size(); i++){
    //     if(find(actualPos.begin(), actualPos.end(), toCheck[i]) != actualPos.end()){
    //         toCheck.erase(toCheck.begin() + i);
    //         i--;
    //     }
    // }

    correctXMove(toCheck);
    for(Point pos:toCheck){
        if(grid[pos.y][pos.x].getIsPiece()){
            return;
        }
    }
    tetrimino.setForm(toCheck);
}

void Grid::correctXMove(std::vector<Point>& nextPos) const { //TO-DO could probably be better // Should maybe be 2 separate check && rectify
    int diff = 0;
    for(Point elem:nextPos){
        if(diff >= 0 && elem.x > (gridWidthSize - 1) && elem.x - (gridWidthSize - 1) > diff)
            diff = elem.x - (gridWidthSize - 1);
        else if(diff <= 0 && elem.x < 0 && elem.x < diff)
            diff = elem.x;
    }

    if(diff == 0) return;
    
    for(Point& elem:nextPos){
        elem.x -= diff;
    }
}

int Grid::clearLine() {
    //TODO could be optimisation?
    int countClearLines = 0;
    for (int y = 0; y < gridHeightSize; y++) {
        bool isFullLine = true;
        for (int x = 0; x < gridWidthSize; x++) {
            if (!grid[y][x].getIsPiece()) {
                isFullLine = false;
                break;
            }
        }
        if (isFullLine) {
            countClearLines ++;
            for (int yy = y; yy > 0; yy--) {
                for (int xx = 0; xx < gridWidthSize; xx++) {
                    grid[yy][xx] = grid[yy-1][xx];
                }
            }
            for (int xx = 0; xx < gridWidthSize; xx++) {
                grid[0][xx] = Cell{Point{0, xx}, "black", false, 1};
            }
        }
    }
    return countClearLines;
}


void Grid::setIsPiece(std::vector<Point> positions, bool isPiece, const std::string& color) {
    for(Point elem:positions){
        grid[elem.y][elem.x].setIsPiece(isPiece);
        grid[elem.y][elem.x].setColor(color);
    }
}

int Grid::getWidth() const {
    return gridWidthSize;
}

int Grid::getHeight() const {
    return gridHeightSize;
}

std::vector<std::vector<Cell>> Grid::getGrid() {
    return grid;
}


std::vector<Cell>& Grid::operator[](size_t index){
    return grid[index];
}
const std::vector<Cell>& Grid::operator[](size_t index)const {
    return grid[index];
}

std::ostream& operator<<(std::ostream& os, Grid obj){
    
    for(size_t y = 0; y < obj.grid.size(); y++){
        for(size_t x = 0; x < obj.grid[0].size(); x++){
            os << obj.grid[y][x].getIsPiece() << ' '; 
        }
        os << "\n";
    }
    os << "\n";
    return os;
}
