#include "../include/joinGameScreen.hpp"

JoinGameScreen::JoinGameScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& serverGame, std::string& currentUsername){
    TextButtonConfig bePlayerButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(300, 300),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(100, 223, 186),
            .callback = [this, screenManager]() {
                std::cout << "Be Player has been clicked" << std::endl;
                isPlayer = true;
                hasChosenRole = true;
            }
        },
        .string = "Be Player",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(bePlayerButtonConfig);

    TextButtonConfig beObserverButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(900, 300),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(100, 223, 186),
            .callback = [this, screenManager]() {
                std::cout << "Be Observer has been clicked" << std::endl;
                isPlayer = false;
                hasChosenRole = true;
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
                std::cout<<"j'ai appuyé sur goToMatchmakingScreen"<< std::endl;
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
    if (!hasChosenRole) {
        for (size_t i = 0; i < 2; ++i) {
            buttonVector[i].handleEvent(event);
        }
    } else {
        for (TextButton& button : buttonVector) {
            button.handleEvent(event);
        }
        for (InputBox& box : inputBoxVector) {
            box.handleEvent(event);
        }
    }
}

void JoinGameScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    if (!hasChosenRole) {
        for (size_t i = 0; i < 2; ++i) {
            target.draw(buttonVector[i], states);
        }
    } else {
        for (const TextButton& button : buttonVector) {
            target.draw(button, states);
        }
        for (const InputBox& box : inputBoxVector) {
            target.draw(box, states);
        }
    }
}

void JoinGameScreen::launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet, ScreenManager* screenManager, bool isPlayer, std::string& currentUsername){
    std::cout <<"je suis dans launchMatchmaking"<<std::endl;
    serverGameController.send(packet);
    packet.clear();
    if (serverGameController.receive(packet) == sf::Socket::Done)
    {
        std::cout <<"serverGameController a bien renvoyé mon paquet"<<std::endl;
        StatusInternetCode statusCode;
        packet >> statusCode;
        if(statusCode == StatusInternetCode::SUCCESS_OK)
        {        
            std::cout <<"Le traitement s'est semble t'il bien passé"<<std::endl;
            int gamePort;
            packet >> gamePort;
            if (gameServer.connect("127.0.0.1", gamePort) == sf::Socket::Done){
                std::cout<<"je suis connecté à gameServer au port "<< gamePort<< std::endl;
                StatusInternetCode statusInternetCode;
                std::string isPlayerObserver;
                TypeGameId typeGameId;
                if(isPlayer)
                {
                    packet.clear();
                    std::cout << "je vais dire à serverGame que je suis joueur" << std::endl;
                    packet << "Be Player" << currentUsername; 
                    std::cout << "je suis le joueur" << currentUsername <<std::endl; 
                    gameServer.send(packet);
                    packet.clear();
                    if (gameServer.receive(packet) == sf::Socket::Done){
                        std::cout << "j'ai bien recu de gameServer" << std::endl; 
                        if (!packet.endOfPacket()){
                            std::cout<< "J'ai bien statusInternetCode" << std::endl;
                            packet >> statusInternetCode;
                        }
                        if (!packet.endOfPacket()){
                            packet >> isPlayerObserver;
                            std::cout << "j'ai suis bien un : " << isPlayerObserver <<std::endl;
                        }
                        if (!packet.endOfPacket()){
                            packet >> typeGameId;
                            std::cout<< "il y a bien un typeGameId" << std::endl;
                        }
                    }
                }
                else
                {
                    std::cout << "je ne rentre pas comme un enculé dans observer" << std::endl;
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
                    std::cout<< "je vais allumer le matchmakingScreen" << std::endl;
                    screenManager -> setCurrentScreen(ScreenManager::TypeScreen::MatchmakingScreen);
                    std::cout <<"je suis après setCurrentScreen"<<std::endl;
                    std::cout <<"je suis après setGameServer"<<std::endl;
                }
            }//Tries to connect to GameServ in a loop
            //running = false; //TODO should be stopped when the game is launch not at matchmaking
            // matchmaking(gameServer, serverDB, currentUsername, displayer, gamePort);
        }
    }
    packet.clear();
}