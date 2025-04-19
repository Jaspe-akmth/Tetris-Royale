#include "../include/accountScreen.hpp"


AccountScreen::AccountScreen(ScreenManager* screenManager){
    //init Button
    
    //CreateAccount Button
    TextButtonConfig createAccountButtonConfig ={
        .baseConfig = {
            .position = sf::Vector2f(835, 450),
            .size = sf::Vector2f(170, 60),
            .color = sf::Color(173, 216, 220),
            .callback = [screenManager](){
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
            }
        },
        .string = "Create",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(createAccountButtonConfig);

    //LogginAccount Button
    TextButtonConfig loginAccountButtonConfig{
        .baseConfig = {
            .position = sf::Vector2f(1010, 450),
            .size = sf::Vector2f(170, 60),
            .color = sf::Color(230, 200, 255),
            .callback = [screenManager](){
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
            }
        },
        .string = "Login",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(loginAccountButtonConfig);

    //Exit Button
    TextButtonConfig configExitButton{
        .baseConfig = {
            .position = sf::Vector2f(835, 550),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 105, 97),
            .callback = [screenManager](){
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
            }
        },
        .string = "Exit",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configExitButton);

    //init InputBox
    //Username Box
    InputBoxConfig usernameBoxConfig{
        .position = sf::Vector2f(835, 250),
        .size = sf::Vector2f(300, 40),
        .color = sf::Color::White,
        .placeholder = "Username",
        .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(usernameBoxConfig);
    
    //Password Box
    InputBoxConfig passwordBoxConfig{
        .position = sf::Vector2f(835, 350),
        .size = sf::Vector2f(350, 60),
        .color = sf::Color::White,
        .placeholder = "Password",
        .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(passwordBoxConfig);
}

AccountScreen::~AccountScreen(){}

void AccountScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    for(InputBox& inputBox:inputBoxVector){
        inputBox.handleEvent(event);
    }
}

void AccountScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
    for(InputBox inputBox:inputBoxVector){
        target.draw(inputBox, states);
    }
}

