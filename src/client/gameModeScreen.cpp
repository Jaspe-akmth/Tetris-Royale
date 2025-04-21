#include "../include/gameModeScreen.hpp"

GameModeScreen::GameModeScreen(ScreenManager* screenManager)
{
    const sf::Font& font = ResourceManager::getInstance().getFont("default");

    sf::TcpSocket& serverDB = screenManager->getDBSocket();
    sf::TcpSocket& serverGameController = screenManager->getGameSocket();
    sf::TcpSocket& gameServer = screenManager->getGameServerSocket();
    std::string& currentUsername = screenManager->getUsername();

    InputBoxConfig nbPlayerConfig = {
            .position = sf::Vector2f(620, 70),
            .size = sf::Vector2f(350, 60),
            .placeholder = "Number of Max player",
    };
    inputBoxVector.emplace_back(nbPlayerConfig);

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

    TextButtonConfig endlessButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 150),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),

            .callback = [this, &serverGameController, &gameServer](){
                std::cout << "Endless has been clicked" << std::endl;
                sf::Packet packet;
                packet << "New Game" << 1 << "Endless";
                this->launchMatchmaking(serverGameController, gameServer, packet);
            }
        },
        .string = "Endless",
        .font  = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(endlessButtonConfig);

    TextButtonConfig classicButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 250),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(173, 216, 230),
            .callback = [this, &serverGameController, &gameServer](){
                std::cout << "Classic has been clicked" << std::endl;
                sf::Packet packet;
                packet << "New Game" << this -> inputBoxVector[0].getString() << "Classic";
                this->launchMatchmaking(serverGameController, gameServer, packet);
            },
        },
        .string = "Classic",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(classicButtonConfig);

    TextButtonConfig duelButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 350),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(204, 255, 204),
            .callback = [this, &serverGameController, &gameServer](){
                std::cout << "Duel has been clicked" << std::endl;
                sf::Packet packet;
                packet << "New Game" << 2 << "Duel";
                this->launchMatchmaking(serverGameController, gameServer, packet);
            },
        },
        .string = "Duel",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(duelButtonConfig);

    TextButtonConfig royalButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 450),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 182, 193),
            .callback = [this, &serverGameController, &gameServer](){
                std::cout << "Royal has been clicked" << std::endl;
                sf::Packet packet;
                packet << "New Game" << this -> inputBoxVector[0].getString() << "Royal";
                this->launchMatchmaking(serverGameController, gameServer, packet);
            },
        },
        .string = "Royal",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(royalButtonConfig);

    TextButtonConfig backButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(650, 530),
            .size = sf::Vector2f(200, 50),
            .color = sf::Color(180, 180, 180),
            .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameMenuScreen);}
        },
        .string = "Back",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);
}

GameModeScreen::~GameModeScreen(){}

void GameModeScreen::launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet){

    serverGameController.send(packet);
    packet.clear();
    if (serverGameController.receive(packet) == sf::Socket::Done)
    {
        StatusInternetCode statusCode;
        packet >> statusCode;
        if(statusCode == StatusInternetCode::SUCCESS_OK)
        {
            int gamePort, idPlayer;
            packet >> gamePort >> idPlayer;
            
            sf::Socket::Status status;
            while((status = gameServer.connect("127.0.0.1", gamePort)) != sf::Socket::Done); //Tries to connect to GameServ in a loop
            
            if(isPlayer)
            {
                packet.clear();
                packet << "Be Player" << idPlayer;
                gameServer.send(packet);
            }
            else
            {
                packet.clear();
                packet << "Be Observer" << idPlayer;
                gameServer.send(packet);
            }
            //running = false; //TODO should be stopped when the game is launch not at matchmaking
            // matchmaking(gameServer, serverDB, currentUsername, displayer, gamePort);
        }
    }
    packet.clear();

    setLaunchGame(true);
}

void GameModeScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector)
        button.handleEvent(event);
    for(InputBox& box:inputBoxVector)
        box.handleEvent(event);
}

void GameModeScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(const TextButton& button:buttonVector)
        target.draw(button, states);
    for(const InputBox& box:inputBoxVector)
        target.draw(box, states);
}
