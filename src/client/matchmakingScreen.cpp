#include "../include/matchmakingScreen.hpp"

MatchmakingScreen::MatchmakingScreen(ScreenManager* screenManager, sf::TcpSocket& serverGame, sf::RenderWindow& window) { //TODO add the indexPlayer
    TextButtonConfig startGameButton = {
        .baseConfig{   
            .position = sf::Vector2f(window.getSize().x/2 - buttonVector[2].getSize().x /2, 500),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [this, screenManager](){
                std::cout<<"Lancement du jeu"<<std::endl;
                sf::Packet packet;
                packet << "Launch";
                gameServer->send(packet);
                packet.clear();
                gameServer->receive(packet);
                }
            }
        },
        .string = "Lauch of the game",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(startGameButton);

    TextButtonConfig reloadButton = {
        .baseConfig{   
            .position = sf::Vector2f(window.getSize().x/2 - buttonVector[2].getSize().x /2, 650),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [this, screenManager](){
                this->retrieveListOfPlayersAndObserversNames(screenManager);
            },
        },
        .string = "Reload",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(reloadButton);
    
    TextButtonConfig backButton = {
        .baseConfig{   
            .position = sf::Vector2f(window.getSize().x/2 - buttonVector[2].getSize().x /2, 800),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [screenManager](){
                gameServer.disconnect();
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameModeScreen);
            }
        },
        .string = "Back",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButton);
}

void MatchmakingScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
    //Draw the name of player/obeserver
}

void MatchmakingScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    retrieveMatchmaking();
    //Launch Game ??
}

void MatchmakingScreen::retrieveMatchmaking(){
    sf::Packet packet;
    packet << "Get Matchmaking";
    gameServer->send(packet);
    packet.clear();
    gameServer->receive(packet);
    StatusInternetCode status;
    packet >> status;

    if (status == StatusInternetCode::SUCCESS_OK){
        listPlayers.clear();
        listObservers.clear();
        packet >> listPlayers;
        packet >> listObservers;
    }
}

MatchmakingScreen::~MatchmakingScreen(){}
