
// bool connectToServer(const std::string& ip, unsigned short port) {
//     if (gameServer.connect(ip, port) != sf::Socket::Done) {
//         std::cerr << "Failed to connect to game server." << std::endl;
//         return false;
//     }
//     return true;
// }

#include "../include/matchmakingScreen.hpp"

// Déclaration des variables globales (si elles ne sont pas déjà dans matchmaking.hpp)

MatchmakingScreen::MatchmakingScreen(ScreenManager* screenManager, sf::TcpSocket& serverGame, sf::RenderWindow& window) { //TODO add the indexPlayer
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
            .position = sf::Vector2f(window.getSize().x/2 - buttonVector[2].getSize().x /2, 400),
            .size = sf::Vector2f(500.f, 100.f)
        },
        .string = "waiting for Players...",
        .stringColor = sf::Color::Black
    }; 
    buttonVector.emplace_back(waitingForPlayersButton);
    
    TextButtonConfig startGameButton = {
        .baseConfig{   
            .position = sf::Vector2f(window.getSize().x/2 - buttonVector[2].getSize().x /2, 500),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [this, screenManager](){
                std::cout<<"Lancement du jeu"<<std::endl;
                //TODO make 
                sf::Packet packet;
                packet << "Launch";
                gameServer->send(packet);
                packet.clear();
                gameServer->receive(packet);
                StatusInternetCode statusInternetCode;
                packet >> statusInternetCode;
                if (statusInternetCode == StatusInternetCode::LAUNCH){
                    int idPlayer;
                    screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameGuiScreen);
                    screenManager->getCurrentScreen().setGameServer(gameServer);
                    packet >> idPlayer;
                    screenManager->getCurrentScreen().setIdPlayer(idPlayer); 
                    screenManager->getCurrentScreen().startGame();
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
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameModeScreen);
                //TODO maybe to delete in the serverGame etc...
                //TODO when the host player click on this button, make the other "older" player the new hostPlayer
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
}

void MatchmakingScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
}

void MatchmakingScreen::retrieveListOfPlayersAndObserversNames(ScreenManager* screenManager){
    sf::Packet packet;
    std::cout <<"je suis dans retrieveListOfPlayersAndObserversNames" << std::endl;
    //std::cout << gameServer->getRemotePort() << " " << gameServer->getRemoteAddress() << std::endl;
    packet << "Get Matchmaking";
    std::cout <<"je suis après get matchmaking" << std::endl;
    gameServer->send(packet);
    std::cout <<"je suis après l'envoie vers le serveur" << std::endl;
    packet.clear();
    std::cout <<"je suis après le nettoyage du paquet" << std::endl;
    gameServer->receive(packet);
    StatusInternetCode status;
    packet >> status;
    if (status == StatusInternetCode::SUCCESS_OK){
        std::cout <<"je suis après que le paquet ait été reçu" << std::endl;
        listNameOfPlayers = "";
        listNameOfObservers = "";
        std::vector<std::string> playersName;
        std::vector<std::string> observersName;
        std::cout <<"je suis avant de recevoir playersName" << std::endl;
        packet >> playersName;
        std::cout <<"je suis après de recevoir playersNames et avant de recevoir observerName" << std::endl;
        packet >> observersName;

        for(std::string playerName: playersName){
            listNameOfPlayers += playerName;
            listNameOfPlayers += ", ";
        } 
        // TODO remove the last 2 char of listNameOfPlayers
        std::cout <<"je suis avant de décortiquer observersName" << std::endl;
        for(std::string observerName: observersName){
            listNameOfObservers += observerName;
            listNameOfObservers += ", ";
        }
        std::cout <<"je suis après de décortiquer observersName" << std::endl;
        // TODO remove the last 2 char of listNameOfObservers
        buttonVector[0].setString(listNameOfPlayers);
        buttonVector[1].setString(listNameOfObservers);
    }
    else if (status == StatusInternetCode::LAUNCH){
        int idPlayer;
        screenManager->setCurrentScreen(ScreenManager::TypeScreen::GameGuiScreen);
        screenManager->getCurrentScreen().setGameServer(gameServer);
        packet >> idPlayer;
        screenManager->getCurrentScreen().setIdPlayer(idPlayer); 
        screenManager->getCurrentScreen().startGame();
    } 
}

MatchmakingScreen::~MatchmakingScreen(){}