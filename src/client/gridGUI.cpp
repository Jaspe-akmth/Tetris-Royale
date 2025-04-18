#include "../include/gridGUI.hpp"

GridGUI::GridGUI(Grid& grid, int cellSize, sf::Vector2f origin)
    : grid(grid), cellSize(cellSize), origin(origin) {}

// Dessiner la grid
void GridGUI::draw(sf::RenderWindow& window) {}

// A besoin de sa pour les couleur sfml
sf::Color GridGUI::CouleurEnStr(const std::string& color) {

    static std::unordered_map<std::string, sf::Color> colorMap = {
        {"red", sf::Color::Red},
        {"green", sf::Color::Green},
        {"yellow", sf::Color::Yellow},
        {"blue", sf::Color::Blue},
        {"magenta", sf::Color::Magenta},
        {"cyan", sf::Color::Cyan},
        {"white", sf::Color::White},
        {"orange", sf::Color(255, 165, 0)},
        
    };

    return colorMap[color];
}





