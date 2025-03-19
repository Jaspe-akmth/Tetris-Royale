#pragma once

#include <vector>

#include "cell.hpp"
#include "point.hpp"


enum class TetriminoType { I, O, T, S, Z, L, J, Single };

class Tetriminos {
    
    TetriminoType type;
    std::vector<Point> form;
    std::string color; // Utiliser std::string pour la couleur

public:
    Tetriminos();
    Tetriminos(TetriminoType type, Point pos);
    
    Tetriminos rotate(bool antiClockwise = false);
    bool isValid();

    std::vector<Point>& getForm();
    //Point getPosition() const;
    //TetriminoType getType() const;
    int getWidth() const;
    int getHeight() const;
    void setForm(std::vector<Point> newForm);
    std::string getColor() const; // Utiliser std::string pour la couleur
        
    //void setPosition(int x, int y);
    void setInvalid();

    friend std::ostream& operator<<(std::ostream& os, Tetriminos obj);
};


