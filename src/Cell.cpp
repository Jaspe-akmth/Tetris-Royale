#include <iostream>
#include <string>
#include <ncurses.h>
#include <vector>
#include "Cell.hpp"
#include "Point.hpp"
using namespace std;



Cell::Cell(Point pos,string color,bool isPiece,int size) : pos(pos), color(color), isPiece(isPiece), size(size) {}
string Cell::getColor()const {return color;}
bool Cell::getIsPiece()const {return isPiece;}
void Cell::setColor(string newColor){ color =newColor;}
Point Cell:: getPos()const{return pos;}
void Cell::setIsPiece(){isPiece= !isPiece;}
void Cell::draw()  {cout << "(" <<pos.getX() <<pos.getY()<<")"; }

void Cell::setPos(Point newPos) {    pos = newPos;
}

void rectangle(int y1, int x1, int y2, int x2)
    {
    mvhline(y1, x1, 0, x2-x1);
    mvhline(y2, x1, 0, x2-x1);
    mvvline(y1, x1, 0, y2-y1);
    mvvline(y1, x2, 0, y2-y1);
    mvaddch(y1, x1, ACS_ULCORNER);
    mvaddch(y2, x1, ACS_LLCORNER);
    mvaddch(y1, x2, ACS_URCORNER);
    mvaddch(y2, x2, ACS_LRCORNER);
    }


/*
int main(int argc,char ** argv){

    // initializes the screen 
    // sets up memory and clears the screen
    initscr();
    //prints  a strings(const char* ) to a window

    //printw("hello world");
    //refreshes the screen to match whats in memory
    rectangle(0,0,2,5);
    
   
    refresh();
    // whats  for user input, returns int value of that key
    getch();
    endwin();
    // deallocates memory and ends ncurses
    
}
*/


