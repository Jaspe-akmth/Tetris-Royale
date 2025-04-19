#include "../include/gridGUI.hpp"

GridGUI::GridGUI(Grid& grid, sf::Vector2f origin, int cellSize): grid(grid), cellSize(cellSize), origin(origin) {}

void GridGUI::draw(sf::RenderTarget& target, sf::RenderStates states){

    sf::RectangleShape rect(sf::Vector2f(cellSize - 2, cellSize - 2));

    for (int y = 0; y < grid.getHeight(); ++y) {
        for (int x = 0; x < grid.getWidth(); ++x) {
            const Cell& cell = grid[y][x];

            rect.setPosition(origin.x + x * cellSize, origin.y + y * cellSize);
            rect.setFillColor(getColor(cell.getColor()));
            rect.setOutlineThickness(1);
            rect.setOutlineColor(sf::Color(50, 50, 50));

            target.draw(rect, states);
        }
    }
}


sf::Color GridGUI::getColor(const std::string& color) {

    static std::unordered_map<std::string, sf::Color> colorMap = {
        {"red", sf::Color::Red},
        {"green", sf::Color::Green},
        {"yellow", sf::Color::Yellow},
        {"blue", sf::Color::Blue},
        {"magenta", sf::Color::Magenta},
        {"cyan", sf::Color::Cyan},
        {"white", sf::Color::White},
        {"orange", sf::Color(255, 165, 0)},
        {"black", sf::Color::Black},
    };

    return colorMap[color];
}





