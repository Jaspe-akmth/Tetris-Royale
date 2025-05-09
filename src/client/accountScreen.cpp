#include "../include/accountScreen.hpp"

// Constructor for the AccountScreen class
AccountScreen::AccountScreen(ScreenManager* screenManager, sf::TcpSocket& serverDB, sf::TcpSocket& serverGameController, std::string& currentUsername){

    // Input box for entering the username
    InputBoxConfig usernameBoxConfig{
            .position = sf::Vector2f(790, 250),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color::White,
            .placeholder = "Username",
            .stringColor = sf::Color::Black,
    };
    inputBoxVector.emplace_back(usernameBoxConfig);

    // Input box for entering the password (hidden input)
    InputBoxConfig passwordBoxConfig{
            .position = sf::Vector2f(790, 350),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color::White,
            .placeholder = "Password",
            .stringColor = sf::Color::Black,
            .isConfidential = true, // Hide input characters
    };
    inputBoxVector.emplace_back(passwordBoxConfig);

    // "Create Account" button
    TextButtonConfig createAccountButtonConfig = {
            .baseConfig = {
                    .position = sf::Vector2f(790, 430),
                    .size = sf::Vector2f(170, 60),
                    .color = sf::Color(173, 216, 220),
                    .callback = [screenManager, this, &serverDB]() {

                        std::string username = this->inputBoxVector[0].getString();
                        std::string password = this->inputBoxVector[1].getString();

                        // Check for empty fields
                        if (username.empty() || password.empty()) {
                            ResourceManager::getInstance().playSound("wrong");
                            std::cerr << "Nom d'utilisateur ou mot de passe vide." << std::endl;
                            return;
                        }

                        // Connect to the DB server
                        if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
                            std::cerr << "Erreur de connexion au serveur DB" << std::endl;
                        }

                        // Send account creation request
                        sf::Packet packet;
                        packet << "New Account" << username << password;
                        serverDB.send(packet);
                        packet.clear();

                        // Receive and handle response
                        if (serverDB.receive(packet) == sf::Socket::Done) {
                            StatusInternetCode status;
                            packet >> status;
                            if (status == StatusInternetCode::SUCCESS_OK) {
                                std::cerr << "Compte créé avec succès." << std::endl;
                                ResourceManager::getInstance().playSound("right");
                            } else if (status == StatusInternetCode::BAD_REQUEST) {
                                std::cerr << "Le nom d'utilisateur est déjà utilisé." << std::endl;
                                ResourceManager::getInstance().playSound("wrong");
                            } else {
                                ResourceManager::getInstance().playSound("wrong");
                            }
                        }
                    }
            },
            .string = "Create",
            .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(createAccountButtonConfig);

    // "Login" button
    TextButtonConfig loginAccountButtonConfig{
            .baseConfig = {
                    .position = sf::Vector2f(965, 430),
                    .size = sf::Vector2f(170, 60),
                    .color = sf::Color(230, 200, 255),
                    .callback = [screenManager, this, &serverDB, &serverGameController, &currentUsername]() {
                        std::string username = this->inputBoxVector[0].getString();
                        std::string password = this->inputBoxVector[1].getString();

                        bool success = false;

                        // Check for empty fields
                        if (username.empty() || password.empty()) {
                            ResourceManager::getInstance().playSound("wrong");
                            std::cerr << "Nom d'utilisateur ou mot de passe vide." << std::endl;
                            return;
                        }

                        // Connect to the DB server
                        if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
                            std::cerr << "Erreur de connexion au serveur DB" << std::endl;
                        }

                        // Send login request
                        sf::Packet packet;
                        packet << "Get Account" << username << password;
                        serverDB.send(packet);
                        packet.clear();

                        // Handle server response
                        if (serverDB.receive(packet) == sf::Socket::Done) {
                            StatusInternetCode statusCode;
                            packet >> statusCode;
                            if (statusCode == StatusInternetCode::SUCCESS_OK){
                                success = true;
                                ResourceManager::getInstance().playSound("right");
                                currentUsername = username;
                                serverGameController.connect("127.0.0.1", GAME_CTRL_PORT); // Connect to game controller
                            } else {
                                ResourceManager::getInstance().playSound("wrong");
                                serverDB.disconnect();
                            }
                        }

                        // If login successful, proceed to main screen
                        if (success) {
                            screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
                        }
                    }
            },
            .string = "Login",
            .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(loginAccountButtonConfig);

    // "Exit" button
    TextButtonConfig configExitButton{
            .baseConfig = {
                    .position = sf::Vector2f(790, 530),
                    .size = sf::Vector2f(350, 60),
                    .color = sf::Color(255, 105, 97),
                    .callback = [](){
                        exit(0); // Quit the application
                    }
            },
            .string = "Exit",
            .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(configExitButton);
}

// Destructor for AccountScreen (empty)
AccountScreen::~AccountScreen(){}

// Handle SFML events for all input boxes and buttons
void AccountScreen::handleEvent(const sf::Event& event){
    for(TextButton& button : buttonVector){
        button.handleEvent(event);
    }
    for(InputBox& inputBox : inputBoxVector){
        inputBox.handleEvent(event);
    }
}

// Draw all UI elements (buttons and input boxes) on screen
void AccountScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button : buttonVector){
        target.draw(button, states);
    }
    for(InputBox inputBox : inputBoxVector){
        target.draw(inputBox, states);
    }
}
