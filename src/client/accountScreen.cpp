#include "../include/accountScreen.hpp"

AccountScreen::AccountScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, sf::TcpSocket& serverGameController){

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
            .callback = [this, screenManager, &serverDB](){
                std::string username = inputBoxVector[0].getString();
                std::string password = inputBoxVector[1].getPassword();

                auto sendCreateAccountRequest = [&](const std::string& username, const std::string& password) -> bool {
                    if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
                        std::cerr << "Erreur de connexion au serveur DB" << std::endl;
                        return false;
                    }
                    sf::Packet packet;
                    packet << "New Account" << username << password;
                    serverDB.send(packet);
                    packet.clear();
                    StatusInternetCode status;
                    if (serverDB.receive(packet) == sf::Socket::Done) {
                        packet >> status;
                        serverDB.disconnect();
                        return status == StatusInternetCode::SUCCESS_OK;
                    }
                    serverDB.disconnect();
                    return false;
                };

                bool success = sendCreateAccountRequest(username, password);
                auto& font = ResourceManager::getInstance().getFont("font");
                TextButton::showTemporaryMessage(
                        screenManager -> getWindow(),
                        success ? "Account created!" : "Account creation failed!",
                        font,
                        success ? sf::Color::Green : sf::Color::Red
                );


                screenManager -> setCurrentScreen(ScreenManager::TypeScreen::AccountScreen);
            }
        },
        .string = "Create",
        .stringColor = sf::Color::Black,
/*=======
    TextButtonConfig createAccountButtonConfig = {
            .baseConfig = {
                    .position = sf::Vector2f(835, 450),
                    .size = sf::Vector2f(170, 60),
                    .color = sf::Color(173, 216, 220),
                    .callback = [screenManager, this, &serverDB, &serverGameController, &currentUsername, &font]() {
                        std::string username = inputBoxVector[0].getString();
                        std::string password = inputBoxVector[1].getPassword();

                        auto sendCreateAccountRequest = [&](const std::string& username, const std::string& password) -> bool {
                            if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
                                std::cerr << "Erreur de connexion au serveur DB" << std::endl;
                                return false;
                            }
                            sf::Packet packet;
                            packet << "New Account" << username << password;
                            serverDB.send(packet);
                            packet.clear();
                            StatusInternetCode status;
                            if (serverDB.receive(packet) == sf::Socket::Done) {
                                packet >> status;
                                serverDB.disconnect();
                                return status == StatusInternetCode::SUCCESS_OK;
                            }
                            serverDB.disconnect();
                            return false;
                        };

                        bool success = sendCreateAccountRequest(username, password);
                        auto& font = ResourceManager::getInstance().getFont("font");
                        TextButton::showTemporaryMessage(
                                screenManager->getWindow(),
                                success ? "Account created!" : "Account creation failed!",
                                font,
                                success ? sf::Color::Green : sf::Color::Red
                        );


                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::AccountScreen);
                    }
            },
            .string = "Create",
            .stringColor = sf::Color::Black,
>>>>>>> src/client/accountScreen.cpp*/
    };
    buttonVector.emplace_back(createAccountButtonConfig);


    TextButtonConfig loginAccountButtonConfig{
        .baseConfig = {
            .position = sf::Vector2f(1010, 450),
            .size = sf::Vector2f(170, 60),
            .color = sf::Color(230, 200, 255),
            .callback = [this, screenManager, &serverDB, &serverGameController]() {
                    std::string username = inputBoxVector[0].getString();
                    std::string password = inputBoxVector[1].getPassword();


                    auto sendLoginRequest = [&](const std::string& username, const std::string& password) -> bool {
                        if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
                            std::cerr << "Erreur de connexion au serveur DB" << std::endl;
                            return false;
                        }
                        sf::Packet packet;
                        packet << "Get Account" << username << password;
                        serverDB.send(packet);
                        packet.clear();
                        if (serverDB.receive(packet) == sf::Socket::Done) {
                            StatusInternetCode statusCode;
                            packet >> statusCode;
                            if (statusCode == StatusInternetCode::SUCCESS_OK) {
                                serverGameController.connect("127.0.0.1", GAME_CTRL_PORT);
                                std::cout << "Login successful!" << std::endl;
                                currentUsername = username;
                                return true;
                            } else {
                                std::cout << "Login failed." << std::endl;
                                return false;
                            }
                        }
                        serverDB.disconnect();
                        return false;
                    };
                    bool success = sendLoginRequest(username, password);
                    auto& font = ResourceManager::getInstance().getFont("font");
                    TextButton::showTemporaryMessage(
                            screenManager->getWindow(),
                            success ? "Login successful!" : "Login failed!",
                            font,
                            success ? sf::Color::Green : sf::Color::Red
                    );

                    if (success) {
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
                    }
                }
/*=======
                .callback = [screenManager, this, &serverDB, &serverGameController, &currentUsername, &font]() {
                    std::string username = inputBoxVector[0].getString();
                    std::string password = inputBoxVector[1].getPassword();


                    auto sendLoginRequest = [&](const std::string& username, const std::string& password) -> bool {
                        if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
                            std::cerr << "Erreur de connexion au serveur DB" << std::endl;
                            return false;
                        }
                        sf::Packet packet;
                        packet << "Get Account" << username << password;
                        serverDB.send(packet);
                        packet.clear();
                        if (serverDB.receive(packet) == sf::Socket::Done) {
                            StatusInternetCode statusCode;
                            packet >> statusCode;
                            if (statusCode == StatusInternetCode::SUCCESS_OK) {
                                serverGameController.connect("127.0.0.1", GAME_CTRL_PORT);
                                std::cout << "Login successful!" << std::endl;
                                currentUsername = username;
                                return true;
                            } else {
                                std::cout << "Login failed." << std::endl;
                                return false;
                            }
                        }
                        serverDB.disconnect();
                        return false;
                    };
                    bool success = sendLoginRequest(username, password);
                    auto& font = ResourceManager::getInstance().getFont("font");
                    TextButton::showTemporaryMessage(
                            screenManager->getWindow(),
                            success ? "Login successful!" : "Login failed!",
                            font,
                            success ? sf::Color::Green : sf::Color::Red
                    );

                    if (success) {
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
                    }
                }
>>>>>>> src/client/accountScreen.cpp*/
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




