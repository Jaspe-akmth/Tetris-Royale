
#pragma once
#include <string>

#include "point.hpp"
using namespace std;


class Cell{ 
    
    Point pos ;
    string color;
    bool isPiece ;
    int size;
    
    public:
    
    Cell(Point pos,string color,bool isPiece,int size);
    string getColor () const;
    bool getIsPiece()const;
    void setColor(string newColor);
    Point getPos()const;
    void setPos(Point newPos);
    void switchIsPiece();
    void setIsPiece(bool newIsPiece);





};


