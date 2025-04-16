#include "../include/accountScreen.hpp"


AccountScreen::AccountScreen(){
    //TODO see mainScreen account and {}.arg1 .arg2 } struct for config elem
    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")) {}

    //init Button
    //CreateAccount Button
    TextButtonConfig configCreateAccountButton;
    configCreateAccountButton.position = sf::Vector2f(625, 150);
    configCreateAccountButton.size = sf::Vector2f(350, 60);
    configCreateAccountButton.color = sf::Color(173, 216, 220);
    configCreateAccountButton.string = "Create Account";
    configCreateAccountButton.stringColor = sf::Color::Black;
    configCreateAccountButton.font = &font;
    buttonVector.emplace_back(configCreateAccountButton);

    //LogginAccount Button
    TextButtonConfig configLoginAccountButton;
    configLoginAccountButton.position = sf::Vector2f(625, 250);
    configLoginAccountButton.size = sf::Vector2f(350, 60);
    configLoginAccountButton.color = sf::Color(230, 200, 255);
    configLoginAccountButton.string = "Login Account";
    configLoginAccountButton.stringColor = sf::Color::Black;
    configLoginAccountButton.font = &font;
    buttonVector.emplace_back(configLoginAccountButton);

    //Exit Button
    TextButtonConfig configExitButton;
    configExitButton.position = sf::Vector2f(625, 350);
    configExitButton.size = sf::Vector2f(350, 60);
    configExitButton.color = sf::Color(255, 105, 97);
    configExitButton.string = "Exit";
    configExitButton.stringColor = sf::Color::Black;
    configExitButton.font = &font;
    buttonVector.emplace_back(configExitButton);
}

AccountScreen::~AccountScreen(){}

void AccountScreen::handleEvent(const sf::Event& event){}

void AccountScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}
