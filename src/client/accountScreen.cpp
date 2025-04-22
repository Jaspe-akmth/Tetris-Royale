#include "../include/accountScreen.hpp"


AccountScreen::AccountScreen(ScreenManager* screenManager, sf::TcpSocket* serverDB, sf::TcpSocket* serverGameController){

    //init InputBox
    //Username Box
    InputBoxConfig usernameBoxConfig{
        .position = sf::Vector2f(835, 250),
            .size = sf::Vector2f(300, 40),
            .color = sf::Color::White,
            .placeholder = "Username",
            .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(usernameBoxConfig);

    //Password Box
    InputBoxConfig passwordBoxConfig{
        .position = sf::Vector2f(835, 350),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color::White,
            .placeholder = "Password",
            .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(passwordBoxConfig);
    //init Button
    
    //CreateAccount Button
    TextButtonConfig createAccountButtonConfig ={
        .baseConfig = {
            .position = sf::Vector2f(835, 450),
            .size = sf::Vector2f(170, 60),
            .color = sf::Color(173, 216, 220),
            .callback = [this, screenManager, serverDB](){
                sf::Socket::Status status;
                while((status = serverDB -> connect("127.0.0.1", DB_SERVER_PORT)) != sf::Socket::Done){}

                sf::Packet packet;
                packet << "New Account" << this -> inputBoxVector[0].getString() << this -> inputBoxVector[1].getString();
                // packet << request << username << password
                serverDB->send(packet);
                packet.clear();
                if(serverDB->receive(packet) == sf::Socket::Done){
                    StatusInternetCode statusCode;
                    packet >> statusCode;
                    if(statusCode == StatusInternetCode::SUCCESS_OK){
                        this->inputBoxVector[0].setString("");
                        this->inputBoxVector[1].setString("");
                    }
                }
                serverDB->disconnect();
            }
        },
        .string = "Create",
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(createAccountButtonConfig);

    //LogginAccount Button
    TextButtonConfig loginAccountButtonConfig{
        .baseConfig = {
            .position = sf::Vector2f(1010, 450),
            .size = sf::Vector2f(170, 60),
            .color = sf::Color(230, 200, 255),
            .callback = [this, screenManager, serverDB, serverGameController](){

                sf::Socket::Status status;
                while((status = serverDB -> connect("127.0.0.1", DB_SERVER_PORT)) != sf::Socket::Done){}
                sf::Packet packet;
                packet << "Get Account" << this -> inputBoxVector[0].getString() << this -> inputBoxVector[1].getString();
                // packet << request << username << password

                serverDB->send(packet);
                packet.clear();
                if(serverDB->receive(packet) == sf::Socket::Done){
                    std::cout << "Received info" << std::endl;
                    StatusInternetCode statusCode;
                    packet >> statusCode;
                    if(statusCode == StatusInternetCode::SUCCESS_OK){
                        while((status = serverGameController->connect("127.0.0.1", GAME_CTRL_PORT)) != sf::Socket::Done){}
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
                        this->inputBoxVector[0].setString("");
                        this->inputBoxVector[1].setString("");
                    }
                }
            }
        },
            .string = "Login",
            .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(loginAccountButtonConfig);

    //Exit Button
    TextButtonConfig configExitButton{
        .baseConfig = {
            .position = sf::Vector2f(835, 550),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 105, 97),
            .callback = [](){
                exit(0);
            }
        },
            .string = "Exit",
            .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configExitButton);
}

AccountScreen::~AccountScreen(){}

void AccountScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    for(InputBox& inputBox:inputBoxVector){
        inputBox.handleEvent(event);
    }
}

void AccountScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
    for(InputBox inputBox:inputBoxVector){
        target.draw(inputBox, states);
    }
}

