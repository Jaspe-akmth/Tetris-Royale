#include "../include/leaderboardScreen.hpp"

LeaderboardScreen::LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window){
    
    TextButtonConfig leaderboardTitleButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(window.getSize().x / 2.f - 400 / 2.f, 50),
            .size = sf::Vector2f(400, 50),
            .color = sf::Color(173, 216, 230),
        },
        .string = "=== Leaderboard ===",
        .stringColor = sf::Color::White
    };
    buttonVector.emplace_back(leaderboardTitleButtonConfig);
    //buttonVector.back().setPosition(sf::Vector2f(window.getSize().x / 2.f - buttonVector.getLocalBounds().width / 2.f, 50)); 

    float yOffset = 150;
    int rank = 1;

    //need to add inputBox for to show the leaderboard  

    
    TextButtonConfig backButtonConfig = {
            .baseConfig{
                .position = sf::Vector2f(window.getSize().x / 2.f - 200 / 2.f, yOffset + 40),
                .size = sf::Vector2f(200, 50),
                .color = sf::Color(200, 200, 200),
                .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);}
            },
            .string = "Back",
            .stringColor = sf::Color::Black
        };
    buttonVector.emplace_back(backButtonConfig);
}
LeaderboardScreen::~LeaderboardScreen(){

}

void LeaderboardScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
} 

void LeaderboardScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}
