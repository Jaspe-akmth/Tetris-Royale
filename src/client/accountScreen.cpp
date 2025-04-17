#include "../include/accountScreen.hpp"


AccountScreen::AccountScreen(ScreenManager* screenManager){
    //TODO see mainScreen account and {}.arg1 .arg2 } struct for config elem
    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")) {}

    //init Button
    //CreateAccount Button
    TextButtonConfig configCreateAccountButton ={
        .baseConfig = {
            .position = sf::Vector2f(835, 450),
            .size = sf::Vector2f(170, 60),
            .color = sf::Color(173, 216, 220),
            .callback = [screenManager](){
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
            }
        },
        .string = "Create",
        .font = &font,
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configCreateAccountButton);

    //LogginAccount Button
    TextButtonConfig configLoginAccountButton{
        .baseConfig = {
            .position = sf::Vector2f(1010, 450),
            .size = sf::Vector2f(170, 60),
            .color = sf::Color(230, 200, 255),
            .callback = [screenManager](){
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
            }
        },
        .string = "Login",
        .font = &font,
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configLoginAccountButton);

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
        .font = &font,
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configExitButton);

    //init InputBox
    //Username Box
    InputBoxConfig configUsernameBox{
        .position = sf::Vector2f(835, 250),
        .size = sf::Vector2f(350, 60),
        .color = sf::Color::White,
        .string = "Username",
        .font = &font,
        .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(configUsernameBox);
    
    //Password Box
    InputBoxConfig configPasswordBox{
        .position = sf::Vector2f(835, 350),
        .size = sf::Vector2f(350, 60),
        .color = sf::Color::White,
        .string = "PassWord",
        .font = &font,
        .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(configPasswordBox);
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

