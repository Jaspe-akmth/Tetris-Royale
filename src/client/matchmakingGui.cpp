
// bool connectToServer(const std::string& ip, unsigned short port) {
//     if (gameServer.connect(ip, port) != sf::Socket::Done) {
//         std::cerr << "Failed to connect to game server." << std::endl;
//         return false;
//     }
//     return true;
// }

#include "../include/matchmakingGui.hpp"

// Déclaration des variables globales (si elles ne sont pas déjà dans matchmaking.hpp)

MatchmakingGui::MatchmakingGui(ScreenManager* screenManager, sf::TcpSocket& serverGame, sf::Packet& packet) { //TODO add the indexPlayer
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
        .baseConfig{   .position = sf::Vector2f(960, 500),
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
        .baseConfig{   .position = sf::Vector2f(960, 650),
            .size = sf::Vector2f(350, 60),
            .color = sf::Color(255, 223, 186),
            .callback = [&serverGame, &packet, this](){
                this->retrieveListOfPlayersAndObserversNames(serverGame, packet);
                this->matchmaking();
            }
        },
        .string = "Reload",
        .stringColor = sf::Color::Black
    };

    buttonVector.emplace_back(waitingForPlayersButton);
    TextButtonConfig backButton = {
        .baseConfig{   .position = sf::Vector2f(960, 800),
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



void MatchmakingGui::matchmaking() {
    // sf::Font font;
    // if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")) {
    //     std::cerr << "Failed to load font." << std::endl;
    //     return;
    // }

    // sf::RectangleShape playerButton(sf::Vector2f(350, 60));
    // playerButton.setFillColor(sf::Color(255, 223, 186)); 
    // playerButton.setPosition(620, 150); 
    // sf::Text playerText("Player", font, 30);
    // playerText.setFillColor(sf::Color::Black); 
    // playerText.setPosition(735, 160);

    // sf::RectangleShape observerButton(sf::Vector2f(350, 60));
    // observerButton.setFillColor(sf::Color(255, 223, 186)); 
    // observerButton.setPosition(620, 250); 
    // sf::Text observerText("Observer", font, 30);
    // observerText.setFillColor(sf::Color::Black); 
    // observerText.setPosition(735, 260); 

    // sf::Text waitingText("Waiting for players...", font, 24);
    // waitingText.setFillColor(sf::Color::White);
    //buttonVector[2].setPosition(sf::Vector2f(window.getSize().x/2 - buttonVector[2].getSize().x /2, 400));
    //waitingText.setPosition(window.getSize().x/2 - waitingText.getLocalBounds().width/2, 400);

    StatusInternetCode statusCode;
    //sf::Packet packet;
    //bool roleSelected = false;
    bool isPlayer = false;
    std::string typeUser;
    TypeGameId typeGame;

    // while (window.isOpen() && !roleSelected) {
    //     sf::Event event;
    //     // while (window.pollEvent(event)) {
    //     //     if (event.type == sf::Event::Closed) {
    //     //         window.close();
    //     //         return;
    //     //     }
            
    //     //     if (event.type == sf::Event::MouseButtonPressed) {
    //     //         sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                
    //     //         if (observerButton.getGlobalBounds().contains(mousePos)) {
    //     //             isPlayer = false;
    //     //             packet << "Be Observer" << username;
    //     //             roleSelected = true;
    //     //         }
    //     //         else if (playerButton.getGlobalBounds().contains(mousePos)) {
    //     //             isPlayer = true;
    //     //             packet << "Be Player" << username;
    //     //             roleSelected = true;
    //     //         }
    //     //     }
    //     // }

        
    //     window.clear(sf::Color::Black);
    //     window.draw(playerButton); 
    //     window.draw(playerText); 
    //     window.draw(observerButton);
    //     window.draw(observerText);
    //     window.display();
    // }

    
    gameServer.send(packet);
    
    packet.clear();
    if (gameServer.receive(packet) != sf::Socket::Done) {
        return;
    }

    packet >> statusCode;
    if(statusCode != StatusInternetCode::SUCCESS_OK) {
        return;
    }

    packet >> typeUser >> typeGame;

    //bool gameLaunched = false;
    std::vector<std::string> players, observers;
    sf::Clock refreshClock;
    
    while (window.isOpen() && !gameLaunched) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            
            if (event.type == sf::Event::KeyPressed && 
                (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Return)) {
                sf::Packet launchPacket;
                launchPacket << "Launch";
                gameServer.send(launchPacket);
            }
        }

        // Actualiser la liste des joueurs toutes les secondes
        if (refreshClock.getElapsedTime().asSeconds() >= 1.0f) {
            refreshClock.restart();
            
            sf::Packet requestPacket;
            requestPacket << "Get Matchmaking";
            gameServer.send(requestPacket);
            
            sf::Packet responsePacket;
            if (gameServer.receive(responsePacket) == sf::Socket::Done) {
                StatusInternetCode responseCode;
                responsePacket >> responseCode;
                
                if (responseCode == StatusInternetCode::LAUNCH) {
                    gameLaunched = true;
                    break;
                }
                
                players.clear();
                observers.clear();
                responsePacket >> players >> observers;
            }
        }

        sf::sleep(sf::milliseconds(100)); 
        window.clear(sf::Color::Black);
        
        // Afficher la liste des joueurs
        float yPos = 200;
        sf::Text playersTitle("Players:", font, 24);
        playersTitle.setPosition(100, yPos);
        window.draw(playersTitle);
        yPos += 40;
        
        for (const auto& player : players) {
            sf::Text playerText(player, font, 20);
            playerText.setPosition(120, yPos);
            window.draw(playerText);
            yPos += 30;
        }
        
        yPos += 20;
        sf::Text observersTitle("Observers:", font, 24);
        observersTitle.setPosition(100, yPos);
        window.draw(observersTitle);
        yPos += 40;
        
        for (const auto& observer : observers) {
            sf::Text observerText(observer, font, 20);
            observerText.setPosition(120, yPos);
            window.draw(observerText);
            yPos += 30;
        }
        
        sf::Text instructionText("Press Enter to launch game", font, 20);
        instructionText.setPosition(window.getSize().x/2 - instructionText.getLocalBounds().width/2, 
                                 window.getSize().y - 50);
        window.draw(instructionText);
        
        window.display();
    }

    // Lancement du jeu
    if (gameLaunched) {
        //TODO
        std::cout<<"Lancement"<<std::endl;
    }
}

void MatchmakingGui::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}

void MatchmakingGui::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
}

void MatchmakingGui::retrieveListOfPlayersAndObserversNames(sf::TcpSocket& serverGame, sf::Packet& packet){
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
/*
void matchmaking(sf::RenderWindow& window, std::string username,) {
    sf::Font font;
    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")) {
        std::cerr << "Failed to load font." << std::endl;
        return;
    }

    // Création des boutons
    sf::RectangleShape playerButton(sf::Vector2f(350, 60));
    playerButton.setFillColor(sf::Color(255, 223, 186)); 
    playerButton.setPosition(620, 150); 
    sf::Text playerText("Player", font, 30);
    playerText.setFillColor(sf::Color::Black); 
    playerText.setPosition(735, 160);

    sf::RectangleShape observerButton(sf::Vector2f(350, 60));
    observerButton.setFillColor(sf::Color(255, 223, 186)); 
    observerButton.setPosition(620, 250); 
    sf::Text observerText("Observer", font, 30);
    observerText.setFillColor(sf::Color::Black); 
    observerText.setPosition(735, 260); 

    StatusInternetCode statusCode;
    sf::Packet packet;

    packet.clear();
    bool matchmakingDone = false;
    sf::Clock clock;
    bool role = false;

    while (window.isOpen() && !matchmakingDone) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            
            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                if (observerButton.getGlobalBounds().contains(mousePos)) {
                    role = true;
                    std::cout << "observer" << std::endl;
                    packet << "Be Observer";
                }
                else if (playerButton.getGlobalBounds().contains(mousePos)) {
                    role = true;
                    std::cout << "player" << std::endl;
                    packet << "Be Player";
                }
                if (role){
                
                packet << username;
                gameServer.send(packet);               
                std::string typeUser;
                TypeGameId typeGame;

                if (gameServer.receive(packet) != sf::Socket::Done)
                {
                    return;
                }
                packet >> statusCode;
                if(statusCode != StatusInternetCode::SUCCESS_OK)
                    return;
                packet >> typeUser >> typeGame;
                }

            }
        }

        // Affichage
        window.clear(sf::Color::Black);
        window.draw(playerButton); 
        window.draw(playerText); 
        window.draw(observerButton);
        window.draw(observerText);
        window.display();

        
    }
}*/

/*
void matchmaking(sf::RenderWindow& window, const std::string& gameMode, const std::string& username) {
    sf::Font font;
    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")) {
        std::cerr << "Failed to load font." << std::endl;
        return;
    }

    // Envoi du mode de jeu au serveur
    sf::Packet packet;
    packet << "Create Matchmaking" << gameMode << username;
    if (gameServer.send(packet) != sf::Socket::Done) {
        std::cout<<"echec"<<std::endl;
        return;
    }

    // Interface d'attente
    sf::Text title("Matchmaking - " + gameMode, font, 50);
    title.setFillColor(sf::Color::White);
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);

    sf::Text waitingText("Waiting for players...", font, 30);
    waitingText.setFillColor(sf::Color::White);
    waitingText.setPosition(window.getSize().x / 2.f - waitingText.getLocalBounds().width / 2.f, 200);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
        }

        // Vérification de l'état du matchmaking
        packet.clear();
        if (gameServer.receive(packet) == sf::Socket::Done) {
            StatusInternetCode status;
            packet >> status;
            
            if (status == StatusInternetCode::LAUNCH) {
                packet >> idPlayer >> nbPlayer;
                break; // Démarrer le jeu
            }
            else if (status == StatusInternetCode::TIMEOUT) {
                displayMessage(window, "Matchmaking timed out", font);
                return;
            }
        }

        // Affichage
        window.clear(sf::Color::Black);
        window.draw(title);
        window.draw(waitingText);
        window.display();
    }
    
    // Ici on peut lancer le jeu avec les paramètres reçus
    // startGame(window, gameMode, idPlayer, nbPlayer);
}
void matchmaking(sf::RenderWindow& window) {
    sf::Font font;
    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")) {
        std::cerr << "Failed to load font." << std::endl;
        return;
    }

    sf::Text title("Matchmaking", font, 50);
    title.setFillColor(sf::Color::White);
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);

    sf::Text waitingText("Waiting for players...", font, 30);
    waitingText.setFillColor(sf::Color::White);
    waitingText.setPosition(window.getSize().x / 2.f - waitingText.getLocalBounds().width / 2.f, 200);

    sf::Packet packet;
    packet << "Be Player";
    gameServer.send(packet);

    std::vector<std::string> players;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
        }

        packet.clear();
        packet << "Get Matchmaking";
        gameServer.send(packet);

        if (gameServer.receive(packet) == sf::Socket::Done) {
            StatusInternetCode status;
            packet >> status;
            if (status == StatusInternetCode::LAUNCH) {
                break;
            }
            packet >> players;

            window.clear(sf::Color::Black);
            window.draw(title);
            window.draw(waitingText);

            float yOffset = 300;
            for (const auto& player : players) {
                sf::Text playerText(player, font, 24);
                playerText.setFillColor(sf::Color::White);
                playerText.setPosition(100, yOffset);
                yOffset += 40;
                window.draw(playerText);
            }

            window.display();
        }
    }

    packet >> idPlayer;
    nbPlayer = players.size();
}*/