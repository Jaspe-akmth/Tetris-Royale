
#pragma once
#include <string>

#include "point.hpp"


class Cell{ 
    
    Point pos ;
    std::string color;
    bool isPiece ;
    int size;
    
    public:
    
    Cell(Point pos,const std::string& color,bool isPiece,int size);
    std::string getColor () const;
    bool getIsPiece()const;
    void setColor(const std::string& newColor);
    Point getPos()const;
    void setPos(Point newPos);
    void switchIsPiece();
    void setIsPiece(bool newIsPiece);





};


