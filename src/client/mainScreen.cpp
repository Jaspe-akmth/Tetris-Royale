#include "../include/mainScreen.hpp"


MainScreen::MainScreen(ScreenManager* screenManager): Screen(screenManager){
    //TODO Should be delete an be handle by a ressourceManager
    if (!getFont().loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")){}

    //init Button

    //Games Button 
    TextButtonConfig configGamesButton = {
        .baseConfig = {
            .position = sf::Vector2f(620, 150),
            .size= sf::Vector2f(350,60),
            .color = sf::Color(173, 216, 230),
            .callback = [getScreenManager()](){getScreenManager()->setCurrentScreen(ScreenManager::TypeScreen::GameScreen);}
        },
        .string = "Games",
        .font = &getFont(),
        .stringColor = sf::Color::Black
    };
    getButtonVector().emplace_back(configGamesButton);

    //Friends Button
    TextButtonConfig configFriendsButton = {
        .baseConfig = {
            .position = sf::Vector2f(620, 250),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(152, 251, 152),
            .callback = [getScreenManager()](){getScreenManager()->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);}
        },
        .string = "Friends",
        .font = &getFont(),
        .stringColor = sf::Color::Black
    };
    getButtonVector().emplace_back(configFriendsButton);

    //SendChat Button
    TextButtonConfig sendChatButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 350),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 255, 204),
            .callback = [getScreenManager()](){getScreenManager()->setCurrentScreen(ScreenManager::TypeScreen::SendChatMenuScreen);}
        },
        .string = "Send Chat",
        .font = &getFont(),
        .stringColor = sf::Color::Black
    };
    getButtonVector().emplace_back(sendChatButtonConfig);

    //LD Button
    TextButtonConfig leaderboardButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 450),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 182, 193),
            .callback = [getScreenManager()](){getScreenManager()->setCurrentScreen(ScreenManager::TypeScreen::LeaderboardScreen);}
        },
        .string = "Leaderboard",
        .font = &getFont(),
        .stringColor = sf::Color::Black
    };
    getButtonVector().emplace_back(leaderboardButtonConfig);

    //Exit Button
    TextButtonConfig exitButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 550),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 105, 97),
            .callback = [getScreenManager()](){/*screenManager->setCurrentScreen(ScreenManager::TypeScreen::AccountScreen);*/}
        },
        .string = "Exit",
        .font = &getFont(),
        .stringColor = sf::Color::Black
    };

//    getButtonVector().emplace_back(exitButtonConfig);
//    TextButtonConfig backButtonConfig;
//    backButtonConfig.position = sf::Vector2f(700, 550);
//    backButtonConfig.size = sf::Vector2f(200, 50);
//    backButtonConfig.color = sf::Color(180, 180, 180);
//    backButtonConfig.string = "Back";
//    backButtonConfig.stringColor = sf::Color::Black;
//    backButtonConfig.font = &font;
//    getButtonVector().emplace_back(backButtonConfig);
}

MainScreen::~MainScreen(){}

void MainScreen::handleEvent(const sf::Event& event){
    switch(event.type){
        case sf::Event::MouseButtonPressed:
            sf::Vector2f mousePosition = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
            for(TextButton& button:getButtonVector()){
                if(button.hovering(mousePosition)){
                    button.clicked();
                }
            }
            break;
    }
} 

void MainScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:getButtonVectorWithoutReference()){
        target.draw(button, states);
    }
}
