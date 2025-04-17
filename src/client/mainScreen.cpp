#include "../include/mainScreen.hpp"


MainScreen::MainScreen(ScreenManager* screenManager){
    //TODO Should be delete an be handle by a ressourceManager
    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")){}

    //init Button
    //Games Button 
    TextButtonConfig configGamesButton; //Should use {.arg1 \n .arg2 \n ... } but don't work TODO
    configGamesButton.position = sf::Vector2f(620, 150);
    configGamesButton.size= sf::Vector2f(350,60);
    configGamesButton.color = sf::Color(173, 216, 230);
    configGamesButton.string = "Games";
    configGamesButton.stringColor = sf::Color::Black;
    configGamesButton.font = &font;
    configGamesButton.callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::AccountScreen);};
    buttonVector.emplace_back(configGamesButton);

    //Friends Button
    TextButtonConfig configFriendsButton;
    configFriendsButton.position = sf::Vector2f(620, 250);
    configFriendsButton.size = sf::Vector2f(350, 60);
    configFriendsButton.color = sf::Color(152, 251, 152);
    configFriendsButton.string = "Friends";
    configFriendsButton.stringColor = sf::Color::Black;
    configFriendsButton.font = &font;
    buttonVector.emplace_back(configFriendsButton);

    //SendChat Button
    TextButtonConfig sendChatButtonConfig;
    sendChatButtonConfig.position = sf::Vector2f(620, 350);
    sendChatButtonConfig.size = sf::Vector2f(350, 60);
    sendChatButtonConfig.color = sf::Color(255, 255, 204);
    sendChatButtonConfig.string = "Send Chat";
    sendChatButtonConfig.stringColor = sf::Color::Black;
    sendChatButtonConfig.font = &font;
    buttonVector.emplace_back(sendChatButtonConfig);

    //LD Button
    TextButtonConfig leaderboardButtonConfig;
    leaderboardButtonConfig.position = sf::Vector2f(620, 450);
    leaderboardButtonConfig.size = sf::Vector2f(350, 60);
    leaderboardButtonConfig.color = sf::Color(255, 182, 193);
    leaderboardButtonConfig.string = "Leaderboard";
    leaderboardButtonConfig.stringColor = sf::Color::Black;
    leaderboardButtonConfig.font = &font;
    buttonVector.emplace_back(leaderboardButtonConfig);

    //Exit Button
    TextButtonConfig exitButtonConfig;
    exitButtonConfig.position = sf::Vector2f(620, 550);
    exitButtonConfig.size = sf::Vector2f(350, 60);
    exitButtonConfig.color = sf::Color(255, 105, 97);
    exitButtonConfig.string = "Exit";
    exitButtonConfig.stringColor = sf::Color::Black;
    exitButtonConfig.font = &font;

//    buttonVector.emplace_back(exitButtonConfig);
//    TextButtonConfig backButtonConfig;
//    backButtonConfig.position = sf::Vector2f(700, 550);
//    backButtonConfig.size = sf::Vector2f(200, 50);
//    backButtonConfig.color = sf::Color(180, 180, 180);
//    backButtonConfig.string = "Back";
//    backButtonConfig.stringColor = sf::Color::Black;
//    backButtonConfig.font = &font;
//    buttonVector.emplace_back(backButtonConfig);
}

MainScreen::~MainScreen(){}

void MainScreen::handleEvent(const sf::Event& event){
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

void MainScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}
