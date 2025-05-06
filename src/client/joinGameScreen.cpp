#include "../include/joinGameScreen.hpp"

JoinGameScreen::JoinGameScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& serverGame, std::string& currentUsername){
    TextButtonConfig bePlayerButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(1100, 300),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(100, 223, 186),
            .callback = [this]() {
                std::cout << "Be Player has been clicked" << std::endl;
                isPlayer = true;
            }
        },
        .string = "Be Player",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(bePlayerButtonConfig);

    TextButtonConfig beObserverButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(1100, 450),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(100, 223, 186),
            .callback = [this]() {
                std::cout << "Be Observer has been clicked" << std::endl;
                isPlayer = false;
            }
        },
        .string = "Be Observer",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(beObserverButtonConfig);
    
    InputBoxConfig numberOfPortBoxConfig = {
        .position = sf::Vector2f(550, 400),
        .size = sf::Vector2f(350, 60),
        .placeholder = "Which port?"
    };
    inputBoxVector.emplace_back(numberOfPortBoxConfig);

    TextButtonConfig goToMatchmakingScreenButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(550, 550),
            .size = sf::Vector2f(350, 60),
            .callback = [screenManager, this, &serverGameController, &serverGame, &currentUsername](){
                sf::Packet packet;
                packet << "Join Game"<< std::stoi(this->inputBoxVector[0].getString());
                if (typeid(int) == typeid(std::stoi(this->inputBoxVector[0].getString()))){
                    std::cout<<"j'ai bien tapé un chiffre"<< std::endl;
                }
                this->launchMatchmaking(serverGameController, serverGame, packet, screenManager, isPlayer, currentUsername);
            }
        },
        .string = "Go To Matchmaking Screen"
    }; 
    buttonVector.emplace_back(goToMatchmakingScreenButtonConfig);

    TextButtonConfig backButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 700),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(180, 180, 180),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameMenuScreen);}
        },
        .string = "Back",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);
}


JoinGameScreen::~JoinGameScreen(){}

void JoinGameScreen::handleEvent(const sf::Event& event){
    for (TextButton& button : buttonVector) {
        button.handleEvent(event);
    }
    for (InputBox& box : inputBoxVector) {
        box.handleEvent(event);
    }
}

void JoinGameScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    for (const TextButton& button : buttonVector) {
        target.draw(button, states);
    }
    for (const InputBox& box : inputBoxVector) {
        target.draw(box, states);
    }
}

void JoinGameScreen::launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet, ScreenManager* screenManager, bool isPlayer, std::string& currentUsername){
    serverGameController.send(packet);
    packet.clear();
    if (serverGameController.receive(packet) == sf::Socket::Done)
    {
        StatusInternetCode statusCode;
        packet >> statusCode;
        if(statusCode == StatusInternetCode::SUCCESS_OK)
        {        
            int gamePort;
            packet >> gamePort;
            if (gameServer.connect("127.0.0.1", gamePort) == sf::Socket::Done){
                StatusInternetCode statusInternetCode;
                std::string isPlayerObserver;
                TypeGameId typeGameId;
                if(isPlayer){
                    packet.clear();
                    packet << "Be Player" << currentUsername; 
                    gameServer.send(packet);
                    packet.clear();
                    if (gameServer.receive(packet) == sf::Socket::Done){
                        if (!packet.endOfPacket()){
                            packet >> statusInternetCode;
                        }
                        if (!packet.endOfPacket()){
                            packet >> isPlayerObserver;
                        }
                        if (!packet.endOfPacket()){
                            packet >> typeGameId;
                        }
                    }
                }
                else
                {
                    packet.clear();
                    packet << "Be Observer" << currentUsername; 
                    gameServer.send(packet);
                    packet.clear();
                    if (gameServer.receive(packet) == sf::Socket::Done){
                        packet >> statusInternetCode;
                    }
                }
                packet.clear();
                if (statusInternetCode == StatusInternetCode::SUCCESS_OK){
                    screenManager -> setCurrentScreen(ScreenManager::TypeScreen::MatchmakingScreen);
                }
            }
        }
    }
    packet.clear();
}