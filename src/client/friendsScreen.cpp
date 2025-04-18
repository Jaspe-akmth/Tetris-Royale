#include "friendsScreen.hpp"

FriendsScreen::FriendsScreen(ScreenManager* screenManager): Screen(screenManager){
    if (!getFont().loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")){}

    TextButtonConfig configAddFriendsButton = {
        .baseConfig{
            .position = sf::Vector2f(650, 330),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(200, 230, 255),
            .callback = [getScreenManager()](){getScreenManager()->setCurrentScreen(ScreenManager::TypeScreen::AddFriendsScreen);}
        },
        .string = "Add Friend",
        .font = &getFont(),
        .stringColor = sf::Color::Black
    };
    getButtonVector().emplace_back(configAddFriendsButton);

    TextButtonConfig configDeleteFriendsButton = {
        .baseConfig{
            .position = sf::Vector2f(650, 400),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(255, 200, 200),
            .callback = [getScreenManager()](){getScreenManager()->setCurrentScreen(ScreenManager::TypeScreen::DeleteFriendsScreen);}
        },
        .string = "Delete Friend",
        .font = &getFont(),
        .stringColor = sf::Color::Black
    };
    getButtonVector().emplace_back(configDeleteFriendsButton);

    TextButtonConfig configListFriendsButton = {
        .baseConfig{
            .position = sf::Vector2f(650, 470),
            .size = sf::Vector2f(300, 50),
            .color = sf::Color(220, 255, 220),
            .callback = [getScreenManager()](){getScreenManager()->setCurrentScreen(ScreenManager::TypeScreen::ListFriendsScreen);}
        },
        .string = "Friends List",
        .font = &getFont(),
        .stringColor = sf::Color::Black
    };
    getButtonVector().emplace_back(configListFriendsButton);

}

FriendsScreen::~FriendsScreen(){

}

