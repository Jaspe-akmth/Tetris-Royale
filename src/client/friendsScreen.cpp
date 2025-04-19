#include "../include/friendsScreen.hpp"

FriendsScreen::FriendsScreen(ScreenManager* screenManager){
    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")){}

    TextButtonConfig configAddFriendsButton = {
        .baseConfig{
            .position = sf::Vector2f(650, 330),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(200, 230, 255),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::AddFriendsScreen);}
        },
        .string = "Add Friend",
        .font = &font,
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(configAddFriendsButton);

    TextButtonConfig configDeleteFriendsButton = {
        .baseConfig{
            .position = sf::Vector2f(650, 400),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(255, 200, 200),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::DeleteFriendsScreen);}
        },
        .string = "Delete Friend",
        .font = &font,
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(configDeleteFriendsButton);

    TextButtonConfig configListFriendsButton = {
        .baseConfig{
            .position = sf::Vector2f(650, 470),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(220, 255, 220),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::ListFriendsScreen);}
        },
        .string = "Friends List",
        .font = &font,
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(configListFriendsButton);
}


void FriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}


void FriendsScreen::handleEvent(const sf::Event& event){
    switch(event.type){
        case sf::Event::MouseButtonPressed:
            sf::Vector2f mousePosition = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
            for(TextButton& button:buttonVector){
                if(button.hovering(mousePosition)){
                    button.handleEvent(event);
                }
            }
            break;
    }
}



FriendsScreen::~FriendsScreen(){

}

