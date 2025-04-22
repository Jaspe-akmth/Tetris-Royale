#include "../include/mainScreen.hpp"


MainScreen::MainScreen(ScreenManager* screenManager){
    //init Button

    //Games Button 
    TextButtonConfig configGamesButton = {
        .baseConfig = {
            .position = sf::Vector2f(620, 150),
            .size= sf::Vector2f(350,60),
            .color = sf::Color(173, 216, 230),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameMenuScreen);},
        },
        .string = "Games",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configGamesButton);

    //Friends Button
    TextButtonConfig configFriendsButton = {
        .baseConfig = {
            .position = sf::Vector2f(620, 250),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(152, 251, 152),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);},
        },
        .string = "Friends",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configFriendsButton);

    //SendChat Button
    TextButtonConfig sendChatButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 350),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 255, 204),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::SendChatMenuScreen);},
        },
        .string = "Send Chat",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(sendChatButtonConfig);

    //LD Button
    TextButtonConfig leaderboardButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 450),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 182, 193),
            .callback = [screenManager](){
                // need to retrieve the list of leaderboard before!
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::LeaderboardScreen);},
        },
        .string = "Leaderboard",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(leaderboardButtonConfig);

    //Exit Button
    TextButtonConfig exitButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 550),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 105, 97),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::AccountScreen);},
        },
        .string = "Exit",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(exitButtonConfig);
}

MainScreen::~MainScreen(){}

void MainScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector)
        button.handleEvent(event);
} 

void MainScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}
