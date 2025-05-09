#include "../include/friendsScreen.hpp"

// Constructor for the FriendsScreen class
FriendsScreen::FriendsScreen(ScreenManager* screenManager){
    // "Add Friend" button
    TextButtonConfig addFriendsButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(790, 230),
                    .size = sf::Vector2f(300, 50),
                    .color = sf::Color(200, 230, 255),
                    .callback = [screenManager]() {
                        // Navigate to the Add Friends screen
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::AddFriendsScreen);
                    }
            },
            .string = "Add Friend",            // Button label
            .stringColor = sf::Color::Black    // Text color
    };
    buttonVector.emplace_back(addFriendsButtonConfig);

    // "Delete Friend" button
    TextButtonConfig deleteFriendsButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(790, 300),
                    .size = sf::Vector2f(300, 50),
                    .color = sf::Color(255, 200, 200),
                    .callback = [screenManager]() {
                        // Navigate to the Delete Friends screen
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::DeleteFriendsScreen);
                    }
            },
            .string = "Delete Friend",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(deleteFriendsButtonConfig);

    // "Friends List" button
    TextButtonConfig listFriendsButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(790, 370),
                    .size = sf::Vector2f(300, 50),
                    .color = sf::Color(220, 255, 220),
                    .callback = [screenManager](){
                        // Navigate to the Friends List screen
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::ListFriendsScreen);
                    }
            },
            .string = "Friends List",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(listFriendsButtonConfig);

    // "Back" button
    TextButtonConfig backButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(790, 440),
                    .size = sf::Vector2f(300, 50),
                    .color = sf::Color(200, 200, 200),
                    .callback = [screenManager](){
                        // Re-enable chat and go back to the main screen
                        isChatBlocked.store(false);
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
                    }
            },
            .string = "Back",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);
}

// Destructor for FriendsScreen (no special cleanup)
FriendsScreen::~FriendsScreen(){}

// Handle SFML events for all buttons
void FriendsScreen::handleEvent(const sf::Event& event){
    for(TextButton& button : buttonVector) {
        button.handleEvent(event);
    }
}

// Draw all buttons to the screen
void FriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button : buttonVector){
        target.draw(button, states);
    }
}
