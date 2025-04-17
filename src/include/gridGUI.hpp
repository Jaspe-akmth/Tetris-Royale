#pragma once

#include <SFML/Graphics.hpp>
#include "grid.hpp"
#include <unordered_map>

class GridGUI {

    private:
        Grid& grid;
        int cellSize;
        sf::Vector2f origin;

        sf::Color CouleurEnStr(const std::string& color);
    public:
        GridGUI(Grid& grid, int cellSize = 30, sf::Vector2f origin = {0, 0});

        // Fonction d'affichage principale
        void draw(sf::RenderWindow& window);
};
