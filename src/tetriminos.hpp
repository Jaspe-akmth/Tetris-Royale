#pragma once

#include <vector>

#include "cell.hpp"
#include "point.hpp"


enum class TetriminoType { I, O, T, S, Z, L, J };

class Tetriminos {
    
    TetriminoType type;
    std::vector<Point> form;
    std::string color; // Utiliser std::string pour la couleur

public:
    Tetriminos();
    Tetriminos(TetriminoType type, Point pos);
    void setPosition(int x, int y);
    Tetriminos rotate(bool antiClockwise = false);
    std::vector<Point>& getForm();
    Point getPosition() const;
    TetriminoType getType() const;
    int getWidth() const;
    int getHeight() const;
    void setInvalid();
    bool isValid();
    std::string getColor() const; // Utiliser std::string pour la couleur

    friend std::ostream& operator<<(std::ostream& os, Tetriminos obj);
};


