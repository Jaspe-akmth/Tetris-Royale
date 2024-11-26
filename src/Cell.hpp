
#pragma once
#include <iostream>
#include <string>
#include <tuple>
#include <ncurses.h>
#include <vector>

#include "Point.hpp"
using namespace std;


class Cell{ 
    Point pos ;
    string color;
    bool isPiece ;
    int size;
    public:
    Cell(Point pos,string color,bool isPiece,int size);
    void switchIsPiece();
    void setIsPiece(bool newIsPiece);
    void setPos(Point newPos);
    bool getIsPiece()const;
    Point getPos()const;
    void setColor(string newColor);
    string getColor () const;
    void draw();





};


