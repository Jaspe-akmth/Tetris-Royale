#include <iostream>
#include <vector>
#include <tuple>
#include <string>
#include <array>
using namespace std;

string EMPTY_CASE_COLOR = "WHITE";

struct Point {
  int x = 0, y = 0;
};

class Cell{
  Point pos;
  string color;
  bool isPiece;
  int size;
  public:
    Cell(Point pos, string color, bool isPiece, int size);
    void setIsPiece();
    bool getIsPiece()const;
    Point getPos()const;
    void setColor(string newColor);
    string getColor () const; 
    void draw();



};
Cell::Cell(Point pos, string color,bool isPiece,int size) : pos{pos},color{color},isPiece{isPiece},size{size} {}

string Cell::getColor()const {return color;}
bool Cell::getIsPiece()const {return isPiece;}
void Cell::setColor(string newColor){color = newColor;}
Point Cell:: getPos()const{return pos;}
void Cell::setIsPiece(){isPiece= !isPiece;}
void Cell::draw(){
  //fonction qui affiche un cell
}

class Tetriminos{
  
};


class Grid{
  int gridWidthSize = 10;
  int gridHeightSize = 20;
  vector <vector<Cell>> grid;
  vector <Tetriminos> listPiece;
  public:
    Grid(){
      for(int y=0; y < gridHeightSize; y++){
        vector<Cell> row;
        for(int x=0; x < gridWidthSize; x++){
          row.push_back(Cell {Point{y, x}, EMPTY_CASE_COLOR, false, 1});
        }
        grid.push_back(row);
      }
    }
    void dropPiece();
    void clearLine();
    void drawTerminal(){
      for(int y=0; y < gridHeightSize; y++){
        for(int x=0; x < gridWidthSize; x++){
          grid[y][x].draw();
        }
        cout<<endl;
      }
    }
};










int main(){
  Grid grid;
  grid.drawTerminal();
  return 0;
}


