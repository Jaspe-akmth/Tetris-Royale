#include "../include/addFriendsScreen.hpp"

// Constructor for the AddFriendsScreen class
AddFriendsScreen::AddFriendsScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, std::string& currentUsername){

    // Load font using the ResourceManager singleton
    const sf::Font& font = ResourceManager::getInstance().getFont("font");

    // Configure the input box for entering the friend's username
    InputBoxConfig inputBoxAddUsernameFriendConfig{
            .position = sf::Vector2f(650, 300),
            .size = sf::Vector2f(600, 60),
            .color = sf::Color(220, 220, 220),
            .placeholder = "Enter your friend's username :",
            .stringColor = sf::Color::Black,
    };
    // Add the configured input box to the vector
    inputBoxVector.emplace_back(inputBoxAddUsernameFriendConfig);

    // Configure the "Submit" button
    TextButtonConfig submitAddFriendButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(650, 380),
                    .size = sf::Vector2f(600, 60),
                    .color = sf::Color(173, 216, 230),
                    // Define what happens when the "Submit" button is clicked
                    .callback = [screenManager, this, &serverDB, &currentUsername, &font]() {

                        // Retrieve the entered friend's username
                        std::string friendUsername = this -> inputBoxVector[0].getString();

                        // Only proceed if the username is not empty
                        if (!friendUsername.empty()) {
                            sf::Packet friendPacket;
                            // Prepare the packet to send to the server
                            friendPacket << "New Friend" << currentUsername << friendUsername;
                            serverDB.send(friendPacket);
                            friendPacket.clear();

                            // Wait for server response and handle status codes
                            if (serverDB.receive(friendPacket) == sf::Socket::Done) {
                                StatusInternetCode status;
                                friendPacket >> status;
                                if (status == StatusInternetCode::SUCCESS_OK) {
                                    // Play success sound
                                    ResourceManager::getInstance().playSound("right");
                                } else if (status == StatusInternetCode::BAD_REQUEST) {
                                    // Play neutral/confirmation sound
                                    ResourceManager::getInstance().playSound("right");
                                } else {
                                    // Play error sound
                                    ResourceManager::getInstance().playSound("wrong");
                                }
                            }
                        }

                        // Navigate back to the Friends screen
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
                    }
            },
            .string = "Submit",
            .stringColor = sf::Color::Black
    };
    // Add the "Submit" button to the vector
    buttonVector.emplace_back(submitAddFriendButtonConfig);

    // Configure the "Back" button
    TextButtonConfig backButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(650, 460),
                    .size = sf::Vector2f(600, 60),
                    .color = sf::Color(180, 180, 180),
                    // Return to Friends screen when clicked
                    .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);}
            },
            .string = "Back",
            .stringColor = sf::Color::Black
    };
    // Add the "Back" button to the vector
    buttonVector.emplace_back(backButtonConfig);
}

// Destructor for AddFriendsScreen (currently does nothing)
AddFriendsScreen::~AddFriendsScreen(){

}

// Handle SFML events for all buttons and input boxes
void AddFriendsScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    for(InputBox& inputBox:inputBoxVector){
        inputBox.handleEvent(event);
    }
}

// Draw the screen's UI elements (buttons and input boxes)
void AddFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
    for(InputBox inputBox:inputBoxVector){
        target.draw(inputBox, states);
    }
}
