#pragma once

#include "user.hpp"

class Player: public User{
    private:
        int combo;// nombre de ligne cassé d'AFFILÉ (pas le nombre en une fois) => pas pour malus/bonus.
        int score; //Use for energy in Royale competition

    public:
        Player();
        void addCombo(int amount=1);
        void setScore(int newScore);
        int getScore() const;
        void addScore(int amount);
        void resetCombo();
        int getCombo() const;

        ~Player();
};