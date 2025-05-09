#include "../include/deleteFriendsScreen.hpp"

// Constructor for the DeleteFriendsScreen class
DeleteFriendsScreen::DeleteFriendsScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, std::string& currentUsername){

    // Load font using the ResourceManager singleton
    const sf::Font& font = ResourceManager::getInstance().getFont("font");

    // Configure the "Delete" button
    TextButtonConfig submitDeleteFriendButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(650, 380),
                    .size = sf::Vector2f(600, 60),
                    .color = sf::Color(173, 216, 230),
                    // Define the behavior when the "Delete" button is clicked
                    .callback = [screenManager, this, &serverDB, &currentUsername, &font]() {
                        // Retrieve the entered friend's username
                        std::string friendUsername = inputBoxVector[0].getString();

                        // Only proceed if the username is not empty
                        if (!friendUsername.empty()) {
                            sf::Packet friendPacket;
                            // Prepare and send the packet to the server to request deletion
                            friendPacket << "Del Friend" << currentUsername << friendUsername;
                            serverDB.send(friendPacket);
                            friendPacket.clear();

                            // Receive and handle the server's response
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
            .string = "Delete",
            .stringColor = sf::Color::Black
    };
    // Add the "Delete" button to the button vector
    buttonVector.emplace_back(submitDeleteFriendButtonConfig);

    // Configure the "Back" button
    TextButtonConfig backButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(650, 460),
                    .size = sf::Vector2f(600, 60),
                    .color = sf::Color(180, 180, 180),
                    // Return to the Friends screen when clicked
                    .callback = [screenManager](){
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
                    }
            },
            .string = "Back",
            .stringColor = sf::Color::Black
    };
    // Add the "Back" button to the button vector
    buttonVector.emplace_back(backButtonConfig);

    // Configure the input box for entering the username to delete
    InputBoxConfig inputBoxDeleteUsernameFriendConfig = {
            .position = sf::Vector2f(650, 300),
            .size = sf::Vector2f(600, 60),
            .color = sf::Color(220, 220, 220),
            .placeholder = "Enter the username to delete :",
            .stringColor = sf::Color::Black,
    };
    // Add the configured input box to the input box vector
    inputBoxVector.emplace_back(inputBoxDeleteUsernameFriendConfig);
}

// Destructor for DeleteFriendsScreen (currently does nothing)
DeleteFriendsScreen::~DeleteFriendsScreen(){

}

// Handle SFML events for all buttons and input boxes
void DeleteFriendsScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    for(InputBox& inputBox:inputBoxVector){
        inputBox.handleEvent(event);
    }
}

// Draw the screen's UI elements (buttons and input boxes)
void DeleteFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
    for(InputBox inputBox:inputBoxVector){
        target.draw(inputBox, states);
    }
}
