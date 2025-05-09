#include "../include/accountScreen.hpp"

AccountScreen::AccountScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, sf::TcpSocket& serverGameController, std::string& currentUsername){

    InputBoxConfig usernameBoxConfig{
            .position = sf::Vector2f(790, 250),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color::White,
            .placeholder = "Username",
            .stringColor = sf::Color::Black,

    };
    inputBoxVector.emplace_back(usernameBoxConfig);

    InputBoxConfig passwordBoxConfig{
            .position = sf::Vector2f(790, 350),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color::White,
            .placeholder = "Password",
            .stringColor = sf::Color::Black,
            .isConfidential = true,
    };
    inputBoxVector.emplace_back(passwordBoxConfig);

    TextButtonConfig createAccountButtonConfig = {
            .baseConfig = {
                    .position = sf::Vector2f(790, 430),
                    .size = sf::Vector2f(170, 60),
                    .color = sf::Color(173, 216, 220),
                    .callback = [screenManager, this, &serverDB, &currentUsername]() {

                        std::string username = this -> inputBoxVector[0].getString();
                        std::string password = this -> inputBoxVector[1].getString();

                        bool success = false;

                        if (username.empty() || password.empty()) {
                            ResourceManager::getInstance().playSound("wrong");
                            std::cerr << "Nom d'utilisateur ou mot de passe vide." << std::endl;
                            return;
                        }

                        if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
                            std::cerr << "Erreur de connexion au serveur DB" << std::endl;
                        }

                        sf::Packet packet;
                        packet << "New Account" << username << password;
                        serverDB.send(packet);
                        packet.clear();

                        if (serverDB.receive(packet) == sf::Socket::Done) {
                            StatusInternetCode status;
                            packet >> status;
                            if (status == StatusInternetCode::SUCCESS_OK) {
                                std::cerr << "Compte créé avec succès." << std::endl;
                                ResourceManager::getInstance().playSound("right");
                                currentUsername = username;
                                success = true;
                            } else if (status == StatusInternetCode::BAD_REQUEST) {
                                std::cerr << "Le nom d'utilisateur est déjà utilisé." << std::endl;
                                ResourceManager::getInstance().playSound("wrong");
                            } else {
                                ResourceManager::getInstance().playSound("wrong");
                            }
                        }

                        if (success) {
                            screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
                        }
                    }
            },
            .string = "Create",
            .stringColor = sf::Color::Black,

    };
    buttonVector.emplace_back(createAccountButtonConfig);


    TextButtonConfig loginAccountButtonConfig{
            .baseConfig = {
                    .position = sf::Vector2f(965, 430),
                    .size = sf::Vector2f(170, 60),
                    .color = sf::Color(230, 200, 255),
                    .callback = [screenManager, this, &serverDB, &serverGameController, &currentUsername]() {
                        std::string username = this -> inputBoxVector[0].getString();
                        std::string password = this -> inputBoxVector[1].getString();

                        bool success = false;

                        if (username.empty() || password.empty()) {
                            ResourceManager::getInstance().playSound("wrong");
                            std::cerr << "Nom d'utilisateur ou mot de passe vide." << std::endl;
                            return;
                        }

                        if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
                            std::cerr << "Erreur de connexion au serveur DB" << std::endl;
                        }

                        sf::Packet packet;
                        packet << "Get Account" << username << password;
                        serverDB.send(packet);
                        packet.clear();

                        if (serverDB.receive(packet) == sf::Socket::Done) {
                            StatusInternetCode statusCode;
                            packet >> statusCode;
                            if (statusCode == StatusInternetCode::SUCCESS_OK){
                                success = true;
                                ResourceManager::getInstance().playSound("right");
                                currentUsername = username;
                                serverGameController.connect("127.0.0.1", GAME_CTRL_PORT);
                            } else {
                                ResourceManager::getInstance().playSound("wrong");
                                serverDB.disconnect();
                            }
                        }
                        if (success) {
                            screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
                        }
                    }
            },
            .string = "Login",
            .stringColor = sf::Color::Black,

    };
    buttonVector.emplace_back(loginAccountButtonConfig);


    TextButtonConfig configExitButton{
            .baseConfig = {
                    .position = sf::Vector2f(790, 530),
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
