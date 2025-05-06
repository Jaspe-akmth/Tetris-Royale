#include "../include/matchmakingScreen.hpp"

MatchmakingScreen::MatchmakingScreen(ScreenManager* screenManager, sf::TcpSocket& serverGame, sf::RenderWindow& window): gameServer(serverGame) { //TODO add the indexPlayer
    TextButtonConfig startGameButton = {
        .baseConfig{   
            .position = sf::Vector2f(window.getSize().x/2 - window.getSize().y/2, 500),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [this, screenManager](){
                std::cout<<"Lancement du jeu"<<std::endl;
                sf::Packet packet;
                packet << "Launch";
                gameServer.send(packet);
                packet.clear();
                receiveIdPlayer(packet);
                setLaunchGame(true);
            }
        },
        .string = "Launch of the game",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(startGameButton);

    TextButtonConfig reloadButton = {
        .baseConfig{   
            .position = sf::Vector2f(window.getSize().x/2 - window.getSize().y/2 , 650),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [this, screenManager](){
                this->retrieveMatchmaking();
                showPlayerObserver = true;
            },
        },
        .string = "Reload",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(reloadButton);
    
    TextButtonConfig backButton = {
        .baseConfig{   
            .position = sf::Vector2f(window.getSize().x/2 - window.getSize().y/2 , 800),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [this, screenManager](){
                gameServer.disconnect();
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameModeScreen);
            }
        },
        .string = "Back",
        .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButton);
}
void MatchmakingScreen::receiveIdPlayer(sf::Packet packet){
    if (gameServer.receive(packet) == sf::Socket::Done) {
        StatusInternetCode status;
        packet >> status;

        if (status == StatusInternetCode::LAUNCH) {
            int idPlayer;
            packet >> idPlayer;
            setIdPlayer(idPlayer);
        } else {
            std::cout << "Erreur" << std::endl;
        }
    } else {
        std::cout << "Erreur pas de réponse du serveur" << std::endl;
    }
}

void MatchmakingScreen::drawPlayerObserver(sf::RenderTarget& target, sf::RenderStates states) const {
    sf::Text playerText;
    playerText.setFont(ResourceManager::getInstance().getFont("default"));
    playerText.setCharacterSize(30);
    playerText.setFillColor(sf::Color::White);
    playerText.setPosition(100, 100);

    std::string playerList = "Players: ";
    for (const std::string& player : listPlayers) {
        playerList += player + " ";
    }
    playerText.setString(playerList);

    sf::Text observerText;
    observerText.setFont(ResourceManager::getInstance().getFont("default"));
    observerText.setCharacterSize(30);
    observerText.setFillColor(sf::Color::White);
    observerText.setPosition(100, 150);
    
    std::string observerList = "Observers: ";
    for (const std::string& observer : listObservers) {
        observerList += observer + " ";
    }
    observerText.setString(observerList);
    
    target.draw(playerText, states);
    target.draw(observerText, states);
}

void MatchmakingScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
    if (showPlayerObserver) {
        drawPlayerObserver(target, states);
    }

}

void MatchmakingScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
    retrieveMatchmaking();
}

void MatchmakingScreen::retrieveMatchmaking(){
    sf::Packet packet;
    packet << "Get Matchmaking";
    gameServer.send(packet);
    packet.clear();
    gameServer.receive(packet);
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
