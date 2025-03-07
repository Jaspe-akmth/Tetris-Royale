#pragma once

#include <string>

#include "point.hpp"

class Cell{ 
    private:
        Point pos ;
        std::string color;
        bool isPiece ;
        int size;
        
    public:
        Cell(Point pos,const std::string& color,bool isPiece,int size);
        
        std::string getColor () const;
        bool getIsPiece()const;
        Point getPos()const;
        
        void setColor(const std::string& newColor);
        void setPos(Point newPos);
        void setIsPiece(bool newIsPiece);
        void switchIsPiece();

        friend sf::Packet& operator<<(sf::Packet& packet, Cell& obj){
            packet << obj.pos << obj.color << obj.isPiece;
            return packet;
        } 
        friend sf::Packet& operator>>(sf::Packet& packet, Cell& obj){
            packet >> obj.pos >> obj.color >> obj.isPiece;
            return packet;
        } 
};