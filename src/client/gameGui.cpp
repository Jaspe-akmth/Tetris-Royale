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


void GameGui::startGame() {
    sf::Font* font = ResourceManager::getInstance().getFont("default");
    sf::Text title("Game", *font, 50);
    title.setFillColor(sf::Color::White);
    title.setPosition(target.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);

    sf::RenderWindow* window = dynamic_cast<sf::RenderWindow*>(&target);
    if (!window) {
        std::cerr << "Invalid RenderTarget. Not a RenderWindow." << std::endl;
        return;
    }

    sf::Clock clock;
    while (window->isOpen()) {
        sf::Event event;
        while (window->pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window->close();
        }

        // Récupérer l'état du jeu
        sf::Packet packet;
        packet << "Get Game";
        gameServer.send(packet);

        std::vector<Grid> grids;
        std::vector<int> combos, scores;

        if (gameServer.receive(packet) == sf::Socket::Done) {
            StatusInternetCode status;
            packet >> status;
            if (status == StatusInternetCode::SUCCESS_OK) {
                packet >> grids >> combos >> scores;
            }
        }

        window->clear(sf::Color::Black);
        window->draw(title);

        sf::Vector2f origin(100, 100); // Position d'origine ajustable

        for (size_t i = 0; i < grids.size(); ++i) {
            drawGrid(*window, states, grids[i], origin + sf::Vector2f(i * 250.f, 0));
        }

        for (size_t i = 0; i < scores.size(); ++i) {
            sf::Text scoreText("Score: " + std::to_string(scores[i]), *font, 20);
            scoreText.setFillColor(sf::Color::White);
            scoreText.setPosition(10, 100 + i * 50);
            window->draw(scoreText);

            sf::Text comboText("Combo: " + std::to_string(combos[i]), *font, 20);
            comboText.setFillColor(sf::Color::Cyan);
            comboText.setPosition(10, 120 + i * 50);
            window->draw(comboText);
        }

        if (isPlayer) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::E)) {
                window->close();
                return;
            }

            char input = '\0';
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::N)) input = 'n';
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::P)) input = 'p';
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1)) input = '1';
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2)) input = '2';
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3)) input = '3';
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4)) input = '4';
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num5)) input = '5';

            if (input != '\0') {
                packet.clear();
                packet << "Give input" << input;
                gameServer.send(packet);

                if (gameServer.receive(packet) == sf::Socket::Done) {
                    StatusInternetCode requestStatus;
                    packet >> requestStatus;
                    if (requestStatus == StatusInternetCode::END_OF_GAME) {
                        window->close();
                        return;
                    }
                }
            }
        }

        //window->display();
        sf::sleep(sf::milliseconds(50)); 
    }
}
