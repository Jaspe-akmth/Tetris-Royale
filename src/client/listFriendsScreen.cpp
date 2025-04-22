#include "../include/listFriendsScreen.hpp"

ListFriendsScreen::ListFriendsScreen(ScreenManager* screenManager){
    TextButtonConfig backButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(700, 700),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(255, 105, 97),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);}
        },
        .string = "Back",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);

    TextButtonConfig friendsListTitleButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(600, 20),
            .size = sf::Vector2f(400, 50),
            .color = sf::Color(173, 216, 230),
        },
        .string = "~ Friends List ~",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(friendsListTitleButtonConfig);
} 

ListFriendsScreen::~ListFriendsScreen(){

}

void ListFriendsScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
} 

void ListFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}
