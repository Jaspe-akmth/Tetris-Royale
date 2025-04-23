#include "../include/gameModeScreen.hpp"

GameModeScreen::GameModeScreen(ScreenManager* screenManager){
    TextButtonConfig endlessButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 150),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [this](){
                std::cout << "Endless has been clicked" << std::endl;
                setLaunchGame(true);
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

GameModeScreen::~GameModeScreen(){}

void GameModeScreen::handleEvent(const sf::Event& event){
    for(TextButton button:buttonVector)
        button.handleEvent(event);
}

void GameModeScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector)
        target.draw(button, states);
}
