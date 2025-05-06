#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>

#include "../include/serverConst.hpp"
#include "../include/screenInclude.hpp"
#include "../include/screenManager.hpp"
#include "../include/resourceManager.hpp"
#include "../include/miniChat.hpp"

#include <memory>

int main(){
    std::string currentUsername;

    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Tetris Royal 99");

    sf::TcpSocket serverDB, serverGameController, gameServer;
    sf::Packet packet;
    ScreenManager screenManager(window, serverDB, serverGameController, gameServer, currentUsername);

    ResourceManager::getInstance();

    MiniChat miniChat(serverDB, currentUsername);

    sf::Music backgroundMusic;
    if (!backgroundMusic.openFromFile("./res/sounds/Menu-Intro.wav")) {
        std::cerr << "Erreur de chargement de la musique" << std::endl;
    } else {
        std::cout << "Musique chargée avec succès1" << std::endl;
        backgroundMusic.setLoop(true); // Joue en boucle
        std::cout << "Musique chargée avec succès" << std::endl;
        backgroundMusic.play();
       
    }

    while (window.isOpen()) {
        sf::Event event;
        MatchmakingScreen* matchmakingScreen = dynamic_cast<MatchmakingScreen*>(&screenManager.getCurrentScreen());

        if (matchmakingScreen && matchmakingScreen->getLaunchGame()) {
            std::cout << "idPlayer is : " << matchmakingScreen->getIdPlayer() << std::endl;
            GameGui gameGui(gameServer, window, sf::RenderStates::Default, matchmakingScreen->getIdPlayer());
            backgroundMusic.stop();
            gameGui.startGame();
            matchmakingScreen->setLaunchGame(false);
            screenManager.setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
        } else {
            window.waitEvent(event);
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            screenManager.getCurrentScreen().handleEvent(event);
            if (!currentUsername.empty()) {
                miniChat.handleEvent(event);
            }
        }

        window.clear(sf::Color::Black);
        window.draw(screenManager.getCurrentScreen());
        if (!currentUsername.empty()) {
            Screen& currentScreen = screenManager.getCurrentScreen();

            if (!dynamic_cast<FriendsScreen*>(&currentScreen) &&
                !dynamic_cast<AddFriendsScreen*>(&currentScreen) &&
                !dynamic_cast<DeleteFriendsScreen*>(&currentScreen) &&
                !dynamic_cast<ListFriendsScreen*>(&currentScreen)
                && !dynamic_cast<LeaderboardScreen*>(&currentScreen)) {
                window.draw(miniChat);
                }
        }
        window.display();
    }
};
