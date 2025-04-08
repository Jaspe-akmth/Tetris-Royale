#include "../include/tetriminos.hpp"


Tetriminos::Tetriminos(): type(TetriminoType::O), form({{-1, -1}}){} // Invalid State

Tetriminos::Tetriminos(TetriminoType type, Point pos): type(type) {
    switch (type) {
        case TetriminoType::I:
            // Straight line
            form = {{0, 2}, {0, 0}, {0, 1}, {0, 3}};
            color = "cyan";
            break;
        case TetriminoType::O:
            // Square
            form = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
            color = "yellow";
            break;
        case TetriminoType::T:
            // T-shape
            form = {{0, 0},{-1, 0},{0, 1},{1, 0}};
            color = "magenta";
            break;
        case TetriminoType::L:
            // L-shape
            form = {{0, 0},{1, 0},{0, -1},{0, -2}};
            color = "orange";
            break;
        case TetriminoType::J:
            // Reverse L-shape
            form = {{0, 0},{-1, 0},{0, -1},{0, -2}};
            color = "blue";
            break;
        case TetriminoType::S:
            // Zigzag
            form = {{0, 0},{0, -1},{1, -1},{-1, 0}};
            color = "green";
            break;
        case TetriminoType::Z:
            // Reverse Zigzag
            form = {{0, 0},{0, -1},{-1, -1},{1, 0}};
            color = "red";
            break;
        case TetriminoType::Single:
            // Single block
            form = {{0, 0}};
            color = "white";
            break;
    }    
    for (Point& elem : form) {
            elem.x += pos.x;
            elem.y += pos.y;
    }
}

// void Tetriminos::setPosition(int x, int y){
//     form[0].x = x;
//     form[0].y = y;
// }

Tetriminos Tetriminos::rotate(bool clockwise){
   Tetriminos res = Tetriminos(*this);
   std::vector<Point>& resForm = res.getForm();
   int rotation = clockwise? 1: -1;
   
   switch(type){
    case TetriminoType::O:
        break;
    
    case TetriminoType::I:
        if(resForm[0].y == resForm[1].y){rotation = 1;}
        else{rotation = -1;}
        [[fallthrough]];
    
    default:
        for (size_t i = 1; i < resForm.size(); ++i){
            resForm[i] -= resForm[0];

            int newX = -1 * rotation * resForm[i].y;
            int newY =      rotation * resForm[i].x;

            resForm[i].x = newX;
            resForm[i].y = newY;
            resForm[i] += resForm[0];
        }
   }
   return res;
}

std::vector<Point>& Tetriminos::getForm(){
    return form;
}

// Point Tetriminos::getPosition() const {
//     return form[0];
// }
// TetriminoType Tetriminos::getType() const {
//     return type;
// }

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


void Tetriminos::setInvalid(){
    type = TetriminoType::O;
    form = {{-1, -1}};
}

bool Tetriminos::isValid(){
    return !(type == TetriminoType::O && form == std::vector<Point>{Point{-1, -1}});
}
 std::ostream& operator<<(std::ostream& os, Tetriminos obj){
    for(Point elem:obj.form)
        os << elem;
    return os;
 }
 std::string Tetriminos::getColor() const {
    return color;
}

void Tetriminos::setForm(std::vector<Point> newForm){
    form = newForm;
}
