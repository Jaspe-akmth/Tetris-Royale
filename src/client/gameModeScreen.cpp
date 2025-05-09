#include "../include/gameModeScreen.hpp"

GameModeScreen::GameModeScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, std::string& currentUsername)
{
    InputBoxConfig nbPlayerConfig = {
            .position = sf::Vector2f(620, 70),
            .size = sf::Vector2f(400, 60),
            .placeholder = "Number of Max player",
    };
    inputBoxVector.emplace_back(nbPlayerConfig);

    TextButtonConfig bePlayerButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(1100, 300),
            .size = sf::Vector2f(250, 50),
            .color = isPlayer ? sf::Color(100, 223, 186) : sf::Color(180, 180, 180),
            .callback = [this]() {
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
            .size = sf::Vector2f(250, 50),
            .color = !isPlayer ? sf::Color(223, 100, 186) : sf::Color(180, 180, 180),
            .callback = [this]() {
                isPlayer = false;
            }
        },
        .string = "Be Observer",
        .font = &ResourceManager::getInstance().getFont("default"),
        .stringColor = sf::Color::Black,
    };
    buttonVector.emplace_back(beObserverButtonConfig);

    TextButtonConfig endlessButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 150),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),

            .callback = [this, &serverGameController, &gameServer, screenManager, &currentUsername](){
                std::cout << "Endless has been clicked" << std::endl;
                sf::Packet packet;
                packet << "New Game" << 1 << "Endless";
                this->launchMatchmaking(serverGameController, gameServer, packet, screenManager, currentUsername);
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
            .callback = [this, &serverGameController, &gameServer, screenManager, &currentUsername](){
                std::cout << "Classic has been clicked" << std::endl;
                maxPlayersToInt();
                if(isInputValid){
                    sf::Packet packet;
                    packet << "New Game" << this->maxPlayers  << "Classic";
                    this->launchMatchmaking(serverGameController, gameServer, packet, screenManager, currentUsername);
                }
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
            .callback = [this, &serverGameController, &gameServer, screenManager, &currentUsername](){
                std::cout << "Duel has been clicked" << std::endl;
                sf::Packet packet;
                packet << "New Game" << 2 << "Duel";
                this->launchMatchmaking(serverGameController, gameServer, packet, screenManager, currentUsername);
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
            .callback = [this, &serverGameController, &gameServer, screenManager, &currentUsername](){
                std::cout << "Royal has been clicked" << std::endl;
                maxPlayersToInt();
                if(isInputValid){
                    sf::Packet packet;
                    packet << "New Game" << maxPlayers << "Royal";
                    this->launchMatchmaking(serverGameController, gameServer, packet, screenManager, currentUsername);                
                }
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

void GameModeScreen::maxPlayersToInt(){
    std::string maxPlayersStr = this->inputBoxVector[0].getString();

    if (maxPlayersStr.empty()) {
        isInputValid = false;
        inputBoxVector[0].setColor(sf::Color::Red);
        return;
    }

    try {
        setMaxPlayers(std::stoi(maxPlayersStr));
        isInputValid = true;
    } catch (const std::invalid_argument& e) {
        std::cout << "Invalid input for max players: " << maxPlayersStr << std::endl;
        isInputValid = false;
    }
}

void GameModeScreen::launchMatchmaking(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, sf::Packet& packet, ScreenManager* screenManager, std::string& currentUsername){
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
            while((status = gameServer.connect("127.0.0.1", gamePort)) != sf::Socket::Done); //Tries to connect to GameServ in a infinite loop

            StatusInternetCode statusInternetCode;
            std::string isPlayerObserver;
            TypeGameId typeGameId;
            if(isPlayer)
            {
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

            if (statusInternetCode == StatusInternetCode::SUCCESS_OK) {
                screenManager -> setCurrentScreen(ScreenManager::TypeScreen::MatchmakingScreen);
                MatchmakingScreen* matchmakingScreen = dynamic_cast<MatchmakingScreen*>(&screenManager->getCurrentScreen());
                if (matchmakingScreen) {
                    matchmakingScreen->setGamePort(gamePort);
                    matchmakingScreen->setGameType(typeGameId); // Transférer le mode de jeu
                }
            }
            //running = false; //TODO should be stopped when the game is launch not at matchmaking
            // matchmaking(gameServer, serverDB, currentUsername, displayer, gamePort);
            packet.clear();        
        }
    }
    packet.clear();
}

void GameModeScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector)
        button.handleEvent(event);
    for(InputBox& box:inputBoxVector)
        box.handleEvent(event);

    inputBoxVector[0].setColor(isInputValid ? sf::Color::White : sf::Color::Red);

    buttonVector[0].setColor(isPlayer ? sf::Color(100, 223, 186) : sf::Color(180, 180, 180));
    buttonVector[1].setColor(!isPlayer ? sf::Color(223, 100, 186) : sf::Color(180, 180, 180));
    
}

void GameModeScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(const TextButton& button:buttonVector)
        target.draw(button, states);
    for(const InputBox& box:inputBoxVector)
        target.draw(box, states);
}
