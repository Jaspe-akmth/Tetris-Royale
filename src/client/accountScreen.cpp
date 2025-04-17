#include "../include/accountScreen.hpp"


AccountScreen::AccountScreen(ScreenManager* screenManager){
    //TODO see mainScreen account and {}.arg1 .arg2 } struct for config elem
    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")) {}

    //init Button
    //CreateAccount Button
    TextButtonConfig configCreateAccountButton ={
        .baseConfig = {
            .position = sf::Vector2f(625, 150),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(173, 216, 220),
            .callback = [screenManager](){
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
            }
        },
        .string = "Create Account",
        .font = &font,
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configCreateAccountButton);

    //LogginAccount Button
    TextButtonConfig configLoginAccountButton{
        .baseConfig = {
            .position = sf::Vector2f(625, 250),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(230, 200, 255),
            .callback =[](){
                std::cout << "Loggin Account Button was clicked" << std::endl;
            },
        },
        .string = "Login Account",
        .font = &font,
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configLoginAccountButton);

    //Exit Button
    TextButtonConfig configExitButton{
        .baseConfig = {
            .position = sf::Vector2f(625, 350),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 105, 97),
            .callback =[](){
                std::cout << "Exit Button was clicked" << std::endl;
            },
        },
        .string = "Exit",
        .font = &font,
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configExitButton);
}

AccountScreen::~AccountScreen(){}

void AccountScreen::handleEvent(const sf::Event& event){
    switch(event.type){
        case sf::Event::MouseButtonPressed:
            sf::Vector2f mousePosition = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
            for(TextButton& button:buttonVector){
                if(button.hovering(mousePosition)){
                    button.clicked();
                }
            }
            break;
    }
}

void AccountScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}
