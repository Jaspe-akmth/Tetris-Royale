#pragma once

#include <SFML/Graphics.hpp>
#include "grid.hpp"
#include <unordered_map>

constexpr int CELL_SIZE = 30;

class GridGUI {

    private:
        Grid& grid;
        int cellSize;
        sf::Vector2f origin;

        sf::Color getColor(const std::string& color);
    public:
        GridGUI(Grid& grid, sf::Vector2f origin, int cellSize = CELL_SIZE);

        void draw(sf::RenderTarget& target, sf::RenderStates states);
};
