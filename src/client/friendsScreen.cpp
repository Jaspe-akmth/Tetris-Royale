#include "../include/friendsScreen.hpp"

FriendsScreen::FriendsScreen(ScreenManager* screenManager){
    TextButtonConfig addFriendsButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 330),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(200, 230, 255),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::AddFriendsScreen);}
        },
        .string = "Add Friend",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(addFriendsButtonConfig);

    TextButtonConfig deleteFriendsButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 400),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(255, 200, 200),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::DeleteFriendsScreen);}
        },
        .string = "Delete Friend",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(deleteFriendsButtonConfig);

    TextButtonConfig listFriendsButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 470),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(220, 255, 220),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::ListFriendsScreen);}
        },
        .string = "Friends List",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(listFriendsButtonConfig);

}

FriendsScreen::~FriendsScreen(){

}

void FriendsScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector)
        button.handleEvent(event);
} 

void FriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}
