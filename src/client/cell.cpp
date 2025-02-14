#include "cell.hpp"
#include "logger.hpp"

Cell::Cell(Point pos,const std::string& color,bool isPiece,int size) : pos(pos), color(color), isPiece(isPiece), size(size) {Logger::add("Constructeur de Cell");}

std::string Cell::getColor()const {return color;}

bool Cell::getIsPiece()const {return isPiece;}

void Cell::setColor(const std::string& newColor){ color = newColor;}

Point Cell::getPos()const{return pos;}

void Cell::setPos(Point newPos) {pos = newPos;}

void Cell::switchIsPiece(){isPiece = !isPiece;}

void Cell::setIsPiece(bool newIsPiece){isPiece = newIsPiece;}
