#include "../include/gameScreen.hpp"

GameScreen::GameScreen(ScreenManager* screenManager){
    
    // Sous-menu Games

    TextButtonConfig createGameButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(650, 330),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(220, 220, 255),
            .callback = [](){
                std::cout << "CreateGame has been clicked" << std::endl;
            }
        },
        .string = "Create Game",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(createGameButtonConfig);

    TextButtonConfig joinGameButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(650, 400),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(255, 255, 220),
            .callback = [](){
                std::cout << "Join Game has been clicked" << std::endl;
            }
        },
        .string = "Join Game",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(joinGameButtonConfig);
    // menu mode de jeu

    TextButtonConfig endlessButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 150),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [](){
                std::cout << "Endless has been clicked" << std::endl;
            }
        },
        .string = "Endless",
        .font  = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(endlessButtonConfig);

    TextButtonConfig classicButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 250),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(173, 216, 230),
            .callback = [](){
                std::cout << "Classic has been clicked" << std::endl;
            },
        },
        .string = "Classic",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(classicButtonConfig);

    TextButtonConfig duelButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 350),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(204, 255, 204),
            .callback = [](){
                std::cout << "Duel has been clicked" << std::endl;
            },
        },
        .string = "Duel",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(duelButtonConfig);

    TextButtonConfig royalButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 450),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 182, 193),
            .callback = [](){
                std::cout << "Royal has been clicked" << std::endl;
            },
        },
        .string = "Royal",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(royalButtonConfig);

}

GameScreen::~GameScreen() {}

void GameScreen::handleEvent(const sf::Event& event) {
    for(const TextButton& button:buttonVector)
        button.handleEvent(event);
}

void GameScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    for(const TextButton& button:buttonVector)
        target.draw(button, states);
}
