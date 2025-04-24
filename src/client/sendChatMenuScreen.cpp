#include "../include/sendChatMenuScreen.hpp"


SendChatMenuScreen::SendChatMenuScreen(ScreenManager* screenManager){
    TextButtonConfig submitAddFriendButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 380),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(152, 251, 152),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::SendChatMenuScreen);}
        },
        .string = "Send",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(submitAddFriendButtonConfig);


    TextButtonConfig backButton = {
        .baseConfig{
            .position = sf::Vector2f(650, 460),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(180, 180, 180),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);}
        },
        .string = "Back",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButton);

    InputBoxConfig inputChatBoxConfig{
        .position = sf::Vector2f(650, 300),
        .size = sf::Vector2f(300, 40),
        .color = sf::Color(220, 220, 220),
        .placeholder = "Enter your message :",
        .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(inputChatBoxConfig);
} 

SendChatMenuScreen::~SendChatMenuScreen(){

}

void SendChatMenuScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    for(InputBox& box:inputBoxVector){
        box.handleEvent(event);
    }
} 

void SendChatMenuScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(const TextButton& button:buttonVector){
        target.draw(button, states);
    }
    for(const InputBox& box:inputBoxVector){
        target.draw(box, states);
    }
}
