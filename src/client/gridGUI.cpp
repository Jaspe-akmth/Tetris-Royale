#include "../include/gridGUI.hpp"

GridGUI::GridGUI(Grid& grid, int cellSize, sf::Vector2f origin)
    : grid(grid), cellSize(cellSize), origin(origin) {}

// Dessiner la grid
void GridGUI::draw(sf::RenderWindow& window) {}

// A besoin de sa pour les couleur sfml
sf::Color GridGUI::CouleurEnStr(const std::string& color) {}





