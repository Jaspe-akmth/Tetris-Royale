#include "../include/addFriendsScreen.hpp"

AddFriendsScreen::AddFriendsScreen(ScreenManager* screenManager){
    const sf::Font& font = ResourceManager::getInstance().getFont("font");
    sf::TcpSocket& serverDB = screenManager->getDBSocket();
    std::string& currentUsername = screenManager->getUsername();
    TextButtonConfig submitAddFriendButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(650, 380),
                    .size = sf::Vector2f(200, 50),
                    .color = sf::Color(152, 251, 152),
                    .callback = [screenManager, this, &serverDB, &currentUsername, &font]() {
                        std::string friendUsername = inputBoxVector[0].getString();

                        if (!friendUsername.empty()) {
                            sf::Packet friendPacket;
                            friendPacket << "New Friend" << currentUsername << friendUsername;
                            serverDB.send(friendPacket);
                            friendPacket.clear();

                            if (serverDB.receive(friendPacket) == sf::Socket::Done) {
                                StatusInternetCode status;
                                friendPacket >> status;
                                if (status == StatusInternetCode::SUCCESS_OK) {
                                    TextButton::showTemporaryMessage(screenManager->getWindow(), "Successfully added " + friendUsername + "!", font, sf::Color::Green);
                                } else if (status == StatusInternetCode::BAD_REQUEST) {
                                    TextButton::showTemporaryMessage(screenManager->getWindow(), "Already in friends list!", font, sf::Color::Red);
                                } else {
                                    TextButton::showTemporaryMessage(screenManager->getWindow(), "Username doesn't exist!", font, sf::Color::Red);
                                }
                            }
                        }

                        // Return to main Friends screen after submit
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
                    }
            },
            .string = "Submit",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(submitAddFriendButtonConfig);

    TextButtonConfig backButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(650, 460),
                    .size = sf::Vector2f(200, 50),
                    .color = sf::Color(180, 180, 180),
                    .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);}
            },
            .string = "Back",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);

    InputBoxConfig inputBoxAddUsernameFriendConfig{
            .position = sf::Vector2f(650, 300),
            .size = sf::Vector2f(380, 60),
            .color = sf::Color(220, 220, 220),
            .placeholder = "Enter your friend's username :",
            .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(inputBoxAddUsernameFriendConfig);
}

AddFriendsScreen::~AddFriendsScreen(){

}

void AddFriendsScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    for(InputBox& inputBox:inputBoxVector){
        inputBox.handleEvent(event);
    }
}

void AddFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
    for(InputBox inputBox:inputBoxVector){
        target.draw(inputBox, states);
    }
}

