#include "../include/gameMenuScreen.hpp"

GameMenuScreen::GameMenuScreen(ScreenManager* screenManager){

    TextButtonConfig createGameButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(800, 300),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(220, 220, 255),
            .callback = [screenManager](){
                std::cout << "CreateGame has been clicked" << std::endl;
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameModeScreen);
            }
        },
        .string = "Create Game",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(createGameButtonConfig);

    TextButtonConfig joinGameButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(800, 370),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(255, 255, 220),
            .callback = [screenManager](){
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::JoinGameScreen);
            }
        },
        .string = "Join Game",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(joinGameButtonConfig);

    TextButtonConfig backButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(800, 450),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(180, 180, 180),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);}
        },
        .string = "Back",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);
}

GameMenuScreen::~GameMenuScreen() {}

void GameMenuScreen::handleEvent(const sf::Event& event) {
    for(TextButton button:buttonVector)
        button.handleEvent(event);
}

void GameMenuScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    for(TextButton button:buttonVector)
        target.draw(button, states);
}
