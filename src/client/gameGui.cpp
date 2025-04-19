#include "../include/gameGui.hpp"
#include <iostream>

GameGui::GameGui(sf::RenderTarget& target,sf::RenderStates states) 
    : target(target), states(states), idPlayer(-1), nbPlayer(0), isPlayer(false), typeGame(TypeGameId::Classic) {}

GameGui::~GameGui() {
    gameServer.disconnect();
}
//overload Draw pour faire: target.draw(grid,states)
void GameGui::drawGrid(sf::RenderTarget& target, sf::RenderStates states, const Grid& grid,sf::Vector2f origin){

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


sf::Color GameGui::getColor(const std::string& color) {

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



void GameGui::startGame(){
    sf::Font * font  = ResourceManager::getInstance().getFont("default");
    sf::Vector2f origin ;
    sf::Text title("Game", font, 50);
    title.setFillColor(sf::Color::White);
    title.setPosition(target.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);

    
    sf::Event event;
    sf::RenderWindow temp=dynamic_cast<sf::RenderWindow>(target);
    while (temp.pollEvent(event)) {
        
   
        sf::Packet packet;
        packet << "Get Game";
        gameServer.send(packet);

        if (gameServer.receive(packet) == sf::Socket::Done) {
            StatusInternetCode status;
            packet >> status;
            if (status == StatusInternetCode::SUCCESS_OK) {
                std::vector<Grid> grids;
                std::vector<int> combos, scores;
                packet >> grids >> combos >> scores;
                temp.clear(sf::Color::Black);
                temp.draw(title);
                for(Grid grid:grids){
                    drawGrid(temp,states,grid,origin);
                }
               
                for (size_t i = 0; i < scores.size(); ++i) {
                    sf::Text scoreText("Score: " + std::to_string(scores[i]), font, 20);
                    scoreText.setFillColor(sf::Color::White);
                    scoreText.setPosition(10, 100 + i * 30);
                    temp.draw(scoreText);

                    sf::Text comboText("Combo: " + std::to_string(combos[i]), font, 20);
                    comboText.setFillColor(sf::Color::Cyan);
                    comboText.setPosition(10, 130 + i * 30);
                    temp.draw(comboText);
                }
            }
        }
        temp.display();
    }
}


