#include "../include/gridGUI.hpp"

GridGUI::GridGUI(Grid& grid, int cellSize, sf::Vector2f origin)
    : grid(grid), cellSize(cellSize), origin(origin) {}

// Dessiner la grid
void GridGUI::draw(sf::RenderWindow& window) {
    for (int y = 0; y < grid.getHeight(); ++y) {
        for (int x = 0; x < grid.getWidth(); ++x) {
            const Cell& cell = grid[y][x];

            sf::RectangleShape rect(sf::Vector2f(cellSize - 2, cellSize - 2));
            rect.setPosition(origin.x + x * cellSize, origin.y + y * cellSize);

            if (cell.getIsPiece()) {
                rect.setFillColor(CouleurEnStr(cell.getColor()));
            } else {
                rect.setFillColor(sf::Color::Black);
            }

            rect.setOutlineThickness(1);
            rect.setOutlineColor(sf::Color(50, 50, 50));
            window.draw(rect); // on devra faire appel a display. a voir avec les autres.
        }
    }
}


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





