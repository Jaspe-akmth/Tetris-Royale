#include "../include/deleteFriendsScreen.hpp"

DeleteFriendsScreen::DeleteFriendsScreen(ScreenManager* screenManager){
    TextButtonConfig submitDeleteFriendButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 380),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(255, 165, 0),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);}
        },
        .string = "Delete",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(submitDeleteFriendButtonConfig);

    TextButtonConfig backButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 460),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(180, 180, 180),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);}
        },
        .string = "Back",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);

    InputBoxConfig inputBoxDeleteUsernameFriendConfig = {
        .position = sf::Vector2f(650, 300),
        .size = sf::Vector2f(380, 40),
        .color = sf::Color(220, 220, 220),
        .placeholder = "Enter the username to delete :",
        .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(inputBoxDeleteUsernameFriendConfig);
} 

DeleteFriendsScreen::~DeleteFriendsScreen(){

}

void DeleteFriendsScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    for(InputBox& inputBox:inputBoxVector){
        inputBox.handleEvent(event);
    }
} 

void DeleteFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
    for(InputBox inputBox:inputBoxVector){
        target.draw(inputBox, states);
    }
}
