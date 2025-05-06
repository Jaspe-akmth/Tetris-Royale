#include "../include/addFriendsScreen.hpp"

AddFriendsScreen::AddFriendsScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, std::string& currentUsername){

    const sf::Font& font = ResourceManager::getInstance().getFont("font");

    InputBoxConfig inputBoxAddUsernameFriendConfig{
            .position = sf::Vector2f(650, 300),
            .size = sf::Vector2f(600, 60),
            .color = sf::Color(220, 220, 220),
            .placeholder = "Enter your friend's username :",
            .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(inputBoxAddUsernameFriendConfig);

    TextButtonConfig submitAddFriendButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(650, 380),
                    .size = sf::Vector2f(600, 60),
                    .color = sf::Color(173, 216, 230),
                    .callback = [screenManager, this, &serverDB, &currentUsername, &font]() {

                        std::string friendUsername = this -> inputBoxVector[0].getString();

                        if (!friendUsername.empty()) {
                            sf::Packet friendPacket;
                            friendPacket << "New Friend" << currentUsername << friendUsername;
                            serverDB.send(friendPacket);
                            friendPacket.clear();

                            if (serverDB.receive(friendPacket) == sf::Socket::Done) {
                                StatusInternetCode status;
                                friendPacket >> status;
                                if (status == StatusInternetCode::SUCCESS_OK) {
                                    ResourceManager::getInstance().playSound("right");
                                } else if (status == StatusInternetCode::BAD_REQUEST) {
                                    ResourceManager::getInstance().playSound("right");
                                } else {
                                    ResourceManager::getInstance().playSound("wrong");
                                }
                            }
                        }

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
                    .size = sf::Vector2f(600, 60),
                    .color = sf::Color(180, 180, 180),
                    .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);}
            },
            .string = "Back",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);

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

