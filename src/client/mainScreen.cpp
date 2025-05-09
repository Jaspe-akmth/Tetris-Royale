#include "../include/mainScreen.hpp"


MainScreen::MainScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& serverDB){
    //init Button
    //Games Button 
    TextButtonConfig configGamesButton = {
        .baseConfig = {
            .position = sf::Vector2f(790, 150),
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
            .position = sf::Vector2f(790, 250),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(152, 251, 152),
            .callback = [screenManager](){
              isChatBlocked.store(true);
              screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
            },
        },
        .string = "Friends",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configFriendsButton);

    //LD Button
    TextButtonConfig leaderboardButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(790, 350),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 182, 193),
            .callback = [screenManager](){
                isChatBlocked.store(true);
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::LeaderboardScreen);},
        },
        .string = "Leaderboard",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(leaderboardButtonConfig);


    TextButtonConfig exitButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(790, 450),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 105, 97),
            .callback = [screenManager, &serverGameController, &serverDB](){
                serverGameController.disconnect();
                serverDB.disconnect();
                exit(0);
            },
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
