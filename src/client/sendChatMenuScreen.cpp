#include "../include/sendChatMenuScreen.hpp"


SendChatMenuScreen::SendChatMenuScreen(ScreenManager* screenManager){
    TextButtonConfig formChatButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 300),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(220, 220, 220),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::ManageChatScreen);}
        },
        .string = "Form Chat",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(formChatButtonConfig);

    TextButtonConfig backButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 380),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(152, 251, 152),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);}
        },
        .string = "Back",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);
} 

SendChatMenuScreen::~SendChatMenuScreen(){

}

void SendChatMenuScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
} 

void SendChatMenuScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}
