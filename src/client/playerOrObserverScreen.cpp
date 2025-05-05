#include "../include/playerOrObserver.hpp"

PlayerOrObserverScreen::PlayerOrObserverScreen(ScreenManager* screenManager) {
    // Bouton "Be Player"
    TextButtonConfig bePlayerButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(300, 300),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(100, 223, 186),
            .callback = [this, screenManager]() {
                std::cout << "Be Player has been clicked" << std::endl;
                isPlayer = true;
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::MatchmakingScreen);
            }
        },
        .string = "Be Player",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(bePlayerButtonConfig);

    TextButtonConfig beObserverButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(900, 300),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(100, 223, 186),
            .callback = [this, screenManager]() {
                std::cout << "Be Observer has been clicked" << std::endl;
                isPlayer = false;
                //screenManager->setCurrentScreen(ScreenManager::TypeScreen::MatchmakingScreen);
            }
        },
        .string = "Be Observer",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(beObserverButtonConfig);

    TextButtonConfig backButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(650, 700),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(180, 180, 180),
            .callback = [screenManager]() {
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameMenuScreen);
            }
        },
        .string = "Back",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(backButtonConfig);
}

PlayerOrObserverScreen::~PlayerOrObserverScreen() {}

void PlayerOrObserverScreen::handleEvent(const sf::Event& event) {
    for (TextButton& button : buttonVector)
        button.handleEvent(event);
}

void PlayerOrObserverScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    for (const TextButton& button : buttonVector) {
        target.draw(button, states);
    }
}