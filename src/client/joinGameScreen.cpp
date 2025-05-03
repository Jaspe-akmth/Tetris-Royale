#include "../include/joinGameScreen.hpp"

JoinGameScreen::JoinGameScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& serverGame){
    TextButtonConfig bePlayerButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(300, 700),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(100, 223, 186),
            .callback = [this](){
                std::cout << "Be Player has been clicked" << std::endl;
                isPlayer = true;    
            }
        },
        .string = "Be Player",
        .font  = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(bePlayerButtonConfig);

    TextButtonConfig beObserverButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(900, 700),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(100, 223, 186),
            .callback = [this](){
                std::cout << "Be Observer has been clicked" << std::endl;
                isPlayer = false;    
            }
        },
        .string = "Be Observer",
        .font  = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(beObserverButtonConfig);

    InputBoxConfig numberOfPortBoxConfig = {
        .position = sf::Vector2f(550.f, 400.f),
        .placeholder = "Which port?"
    };
    inputBoxVector.emplace_back(numberOfPortBoxConfig);

    TextButtonConfig goToMatchmakingScreenButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(550.f, 550.f),
            .callback = [screenManager, this, &serverGameController, &serverGame](){
                sf::Packet packet;
                packet << "Join Game"<< std::stoi(this->inputBoxVector[0].getString());
                this->launchMatchmaking(serverGameController, serverGame, packet, screenManager, isPlayer);
            }
        },
        .string = "Go To Matchmaking Screen"
    }; 
    buttonVector.emplace_back(goToMatchmakingScreenButtonConfig);
}

JoinGameScreen::~JoinGameScreen(){}

void JoinGameScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector)
        button.handleEvent(event);
    for(InputBox& box:inputBoxVector)
        box.handleEvent(event);
}

void JoinGameScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(const TextButton& button:buttonVector)
        target.draw(button, states);
    for(const InputBox& box:inputBoxVector)
        target.draw(box, states);
}

void JoinGameScreen::launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet, ScreenManager* screenManager, bool isPlayer){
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
            if (gameServer.connect("127.0.0.1", gamePort) != sf::Socket::Done); //Tries to connect to GameServ in a loop
            std::cout<<"je suis connecté à gameServer au port "<< gamePort<< std::endl;
            if(isPlayer)
            {
                packet.clear();
                packet << "Be Player";//idPlayer inutile
                gameServer.send(packet);
            }
            else
            {
                packet.clear();
                packet << "Be Observer";//idPlayer inutile
                gameServer.send(packet);
            }
            //running = false; //TODO should be stopped when the game is launch not at matchmaking
            // matchmaking(gameServer, serverDB, currentUsername, displayer, gamePort);
            screenManager -> setCurrentScreen(ScreenManager::TypeScreen::MatchmakingScreen);
        }
    }
    packet.clear();
}