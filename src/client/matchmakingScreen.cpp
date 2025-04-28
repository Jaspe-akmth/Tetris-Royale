
// bool connectToServer(const std::string& ip, unsigned short port) {
//     if (gameServer.connect(ip, port) != sf::Socket::Done) {
//         std::cerr << "Failed to connect to game server." << std::endl;
//         return false;
//     }
//     return true;
// }

#include "../include/matchmakingScreen.hpp"

// Déclaration des variables globales (si elles ne sont pas déjà dans matchmaking.hpp)

MatchmakingScreen::MatchmakingScreen(ScreenManager* screenManager, sf::TcpSocket& serverGame) { //TODO add the indexPlayer
    sf::Packet packet;
    TextButtonConfig playerButton = {
        .baseConfig{   .position = sf::Vector2f(620, 150),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186)
        },
        .string = "Player",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(playerButton);
    //playerText.setPosition(735, 160);

    TextButtonConfig observerButton = {
        .baseConfig{   .position = sf::Vector2f(620, 250),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186)
        },
        .string = "Observer",
        .stringColor = sf::Color::Black
    }; 
    //observerText.setPosition(735, 260); 
    buttonVector.emplace_back(observerButton);

    TextButtonConfig waitingForPlayersButton = {
        .baseConfig{
            .position = sf::Vector2f(screenManager->getWindow().getSize().x/2 - buttonVector[2].getSize().x /2, 400)
        },
        .string = "waiting for Players...",
        .stringColor = sf::Color::Black
    }; 
    buttonVector.emplace_back(waitingForPlayersButton);

    TextButtonConfig startGameButton = {
        .baseConfig{   
            .position = sf::Vector2f(960, 500),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [&serverGame, &packet](){
                std::cout<<"Lancement du jeu"<<std::endl;
                //TODO make 
                //packet << "Launch" << indexOfPlayer;
                serverGame.send(packet);
            }
        },
        .string = "Lauch of the game",
        .stringColor = sf::Color::Black
    };

    TextButtonConfig reloadButton = {
        .baseConfig{   
            .position = sf::Vector2f(960, 650),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [&serverGame, &packet, this](){
                this->retrieveListOfPlayersAndObserversNames(serverGame, packet);
            }
        },
        .string = "Reload",
        .stringColor = sf::Color::Black
    };

    buttonVector.emplace_back(waitingForPlayersButton);
    TextButtonConfig backButton = {
        .baseConfig{   
            .position = sf::Vector2f(960, 800),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [screenManager](){
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameModeScreen);
                //TODO maybe to delete in the serverGame etc...
                //TODO when the host player click on this button, make the other "older" player the new hostPlayer
            }
        },
        .string = "Back",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(waitingForPlayersButton);
}

void MatchmakingScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}

void MatchmakingScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
}

void MatchmakingScreen::retrieveListOfPlayersAndObserversNames(sf::TcpSocket& serverGame, sf::Packet& packet){
    packet << "Get Matchmaking";
    serverGame.send(packet);
    packet.clear();
    serverGame.receive(packet);
    listNameOfPlayers = "";
    listNameOfObservers = "";
    std::vector<std::string> playersName;
    std::vector<std::string> observersName;
    packet >> playersName;
    packet >> observersName;
    for(std::string playerName: playersName){
        listNameOfPlayers += playerName;
        listNameOfPlayers += ", ";
    } 
    // TODO remove the last 2 char of listNameOfPlayers
    for(std::string observerName: observersName){
        listNameOfObservers += observerName;
        listNameOfObservers += ", ";
    }
    // TODO remove the last 2 char of listNameOfObservers
    buttonVector[0].setString(listNameOfPlayers);
    buttonVector[1].setString(listNameOfObservers);
}

MatchmakingScreen::~MatchmakingScreen(){}