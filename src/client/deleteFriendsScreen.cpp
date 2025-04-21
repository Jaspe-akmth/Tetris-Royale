#include "../include/deleteFriendsScreen.hpp"

DeleteFriendsScreen::DeleteFriendsScreen(ScreenManager* screenManager){

    const sf::Font& font = ResourceManager::getInstance().getFont("font");
    sf::TcpSocket& serverDB = screenManager->getDBSocket();
    std::string& currentUsername = screenManager->getUsername();


    TextButtonConfig submitDeleteFriendButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(650, 380),
                    .size = sf::Vector2f(200, 50),
                    .color = sf::Color(255, 165, 0),
                    .callback = [screenManager, this, &serverDB, &currentUsername, &font]() {
                        std::string friendUsername = inputBoxVector[0].getString();

                        if (!friendUsername.empty()) {
                            sf::Packet friendPacket;
                            friendPacket << "Del Friend" << currentUsername << friendUsername;
                            serverDB.send(friendPacket);
                            friendPacket.clear();

                            if (serverDB.receive(friendPacket) == sf::Socket::Done) {
                                StatusInternetCode status;
                                friendPacket >> status;
                                if (status == StatusInternetCode::SUCCESS_OK) {
                                    TextButton::showTemporaryMessage(screenManager->getWindow(), "Deleted " + friendUsername + "!", font, sf::Color::Green);
                                } else if (status == StatusInternetCode::BAD_REQUEST) {
                                    TextButton::showTemporaryMessage(screenManager->getWindow(), "User not in friends list!", font, sf::Color::Red);
                                } else {
                                    TextButton::showTemporaryMessage(screenManager->getWindow(), "Username doesn't exist!", font, sf::Color::Red);
                                }
                            }
                        }

                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
                    }
            },
            .string = "Delete",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(submitDeleteFriendButtonConfig);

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

    InputBoxConfig inputBoxDeleteUsernameFriendConfig = {
            .position = sf::Vector2f(650, 300),
            .size = sf::Vector2f(380, 40),
            .color = sf::Color(220, 220, 220),
            .placeholder = "Enter the username to delete :",
            .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(inputBoxDeleteUsernameFriendConfig);
}

DeleteFriendsScreen::~DeleteFriendsScreen(){

}

void DeleteFriendsScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    for(InputBox& inputBox:inputBoxVector){
        inputBox.handleEvent(event);
    }
}

void DeleteFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
    for(InputBox inputBox:inputBoxVector){
        target.draw(inputBox, states);
    }
}

