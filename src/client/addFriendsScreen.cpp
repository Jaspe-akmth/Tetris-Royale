#include "../include/addFriendsScreen.hpp"

AddFriendsScreen::AddFriendsScreen(ScreenManager* screenManager){
    TextButtonConfig submitAddFriendButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 380),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(152, 251, 152),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);}
        },
        .string = "Submit",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(submitAddFriendButtonConfig);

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

    InputBoxConfig inputBoxAddUsernameFriendConfig{
        .position = sf::Vector2f(650, 300),
        .size = sf::Vector2f(380, 60),
        .color = sf::Color(220, 220, 220),
        .placeholder = "Enter your friend's username :",
        .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(inputBoxAddUsernameFriendConfig);
} 

AddFriendsScreen::~AddFriendsScreen(){

}

void AddFriendsScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    for(InputBox& inputBox:inputBoxVector){
        inputBox.handleEvent(event);
    }
} 

void AddFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
    for(InputBox inputBox:inputBoxVector){
        target.draw(inputBox, states);
    }
}
