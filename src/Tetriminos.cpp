#include "Tetriminos.hpp"

using namespace std;

Tetriminos::Tetriminos(){ // Invalid State
    type = TetriminoType::O;
    form = {{-1, -1}};
}

Tetriminos::Tetriminos(TetriminoType type, Point pos): type(type){
    switch (type) {
        case TetriminoType::I:
            // Straight line
            form = {{2, 0}, {0, 0}, {1, 0}, {3, 0}};
            break;
        case TetriminoType::O:
            // Square
            form = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};
            break;
        case TetriminoType::T:
            // T-shape
            form = {{0, 0},{0, -1},{1, 0},{0, 1}};
            break;
        case TetriminoType::L:
            // L-shape
            form = {{0, 0},{0, 1},{-1, 0},{-2, 0}};
            break;
        case TetriminoType::J:
            // Reverse L-shape
            form = {{0, 0},{0, -1},{-1, 0},{-2, 0}};
            break;
        case TetriminoType::S:
            // Zigzag
            form = {{0, 0},{-1, 0},{-1, 1},{0, -1}};
            break;
        case TetriminoType::Z:
            // Reverse Zigzag
            form = {{0, 0},{-1, 0},{-1, -1},{0, 1}};
            break;
    }    
    for (Point& elem : form) {
            elem.x += pos.x;
            elem.y += pos.y;
    }

}

void Tetriminos::setPosition(int x, int y){
    form[0].x = x;
    form[0].y = y;
}

Tetriminos Tetriminos::rotate(){
   Tetriminos res = Tetriminos(*this);
   switch(type){
    case TetriminoType::I:

        break;
    case TetriminoType::O:
        break;
    default:
        for (size_t i = 1; i < res.getForm().size(); ++i){
            res.getForm()[i] -= res.getForm()[0];

            int newX = res.getForm()[i].y;
            int newY = -res.getForm()[i].x;

            res.getForm()[i].x = newX;
            res.getForm()[i].y = newY;

            res.getForm()[i] += res.getForm()[0];
        }
   }
   return res;
}

vector<Point>& Tetriminos::getForm(){
    return form;
}

Point Tetriminos::getPosition() const {
    return form[0];
}
TetriminoType Tetriminos::getType() const {
    return type;
}

int Tetriminos::getWidth() const {
    int minX = form[0].x > form[1].x? form[1].x: form[0].x;
    int maxX = form[0].x < form[1].x? form[1].x: form[0].x;
    for(size_t i = 2; i< form.size(); i++){
        if(form[i].x < minX) minX = form[i].x;
        if(form[i].x > maxX) maxX = form[i].x;
    }
    return maxX - minX;
}

int Tetriminos::getHeight() const {
    int minY = form[0].y > form[1].y? form[1].y: form[0].y;
    int maxY = form[0].y < form[1].y? form[1].y: form[0].y;
    for(size_t i = 2; i< form.size(); i++){
        if(form[i].y < minY) minY = form[i].y;
        if(form[i].y > maxY) maxY = form[i].y;
    }
    return maxY - minY;
}
