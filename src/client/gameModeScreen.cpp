#include "../include/gameModeScreen.hpp"

GameModeScreen::GameModeScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer){
    InputBoxConfig nbPlayerConfig = {
            .position = sf::Vector2f(620, 70),
            .size = sf::Vector2f(350, 60),
            .placeholder = "Number of Max player",
    };
    inputBoxVector.emplace_back(nbPlayerConfig);


    TextButtonConfig endlessButtonConfig = {
        .baseConfig = {
            .position = sf::Vector2f(620, 150),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [&serverGameController, &gameServer](){
                std::cout << "Endless has been clicked" << std::endl;
                sf::Packet packet;
                packet << "New Game" << 1 << "Endless";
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

//                        running = false; //TODO should be stopped when the game is launch not at matchmaking
//                        matchmaking(gameServer, serverDB, currentUsername, displayer, gamePort);
                    }
                }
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
            .callback = [](){
                std::cout << "Classic has been clicked" << std::endl;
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
            .callback = [](){
                std::cout << "Duel has been clicked" << std::endl;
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
            .callback = [](){
                std::cout << "Royal has been clicked" << std::endl;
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

void GameModeScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector)
        button.handleEvent(event);
    for(InputBox& box:inputBoxVector)
        box.handleEvent(event);
}

void GameModeScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton& button:buttonVector)
        target.draw(button, states);
    for(InputBox& box:inputBoxVector)
        target.draw(box, states);
}
