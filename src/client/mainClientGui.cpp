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

    ResourceManager::getInstance().playMusic("menu");

    while (window.isOpen()) {
        sf::Event event;
        MatchmakingScreen* matchmakingScreen = dynamic_cast<MatchmakingScreen*>(&screenManager.getCurrentScreen());

        if (matchmakingScreen && matchmakingScreen->getLaunchGame()) {
            GameGui gameGui(gameServer, window, serverDB, currentUsername, serverGameController, sf::RenderStates::Default, matchmakingScreen->getIdPlayer(),
                            matchmakingScreen->getGameType());
            ResourceManager::getInstance().stopMusic();
            gameGui.startGame(matchmakingScreen->getIdPlayer(), 2, true,matchmakingScreen->getGameType(), currentUsername);
            matchmakingScreen->setLaunchGame(false);
            screenManager.setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
        } else {
            window.waitEvent(event);
            switch(event.type){
                case sf::Event::Closed:
                    window.close();
                    break;
                case sf::Event::KeyPressed:
                    {
                        switch(event.key.code){
                            case sf::Keyboard::M:
                                ResourceManager::getInstance().stopMusic();
                                break;
                            default:
                                break;
                        }
                        break;
                    }
                default:
                    screenManager.getCurrentScreen().handleEvent(event);
                    break;
            }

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
