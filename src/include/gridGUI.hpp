#pragma once

#include <SFML/Graphics.hpp>
#include "grid.hpp"
#include <unordered_map>

class GridGUI {

    private:
        Grid& grid;
        int cellSize;
        sf::Vector2f origin;   //sert pour le positionne de la grille. Modif en fct de ce qu'on veut

        sf::Color CouleurEnStr(const std::string& color);
    public:
        GridGUI(Grid& grid, int cellSize = 30, sf::Vector2f origin = {0, 0});   //Modif ici pour emplacement

        // Fonction d'affichage principale
        void draw(sf::RenderWindow& window);
};
