#pragma once 

#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <vector>
#include <string>
#include "serverConst.hpp"
#include "screenInclude.hpp"
#include "textButton.hpp"

// Déclaration de la fonction matchmaking
class MatchmakingScreen: public Screen{
    private:
        bool launchGame = false;
        int idPlayer = 0;
        int gamePort = 0;
        
        TypeGameId gameType;
        sf::TcpSocket& gameServer;
        std::vector<std::string> listPlayers;
        std::vector<std::string> listObservers;
        std::vector<TextButton> buttonVector; 
    public: 
        MatchmakingScreen(ScreenManager* screenManager, sf::TcpSocket& serverGame, sf::RenderWindow& window);
        ~MatchmakingScreen();

        void receiveIdPlayer(sf::Packet packet);
        void drawPlayerObserver(sf::RenderTarget& target, sf::RenderStates states) const;
        void retrieveMatchmaking();
        void handleEvent(const sf::Event& event) override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

        void setIdPlayer(int id){idPlayer = id;};
        int getIdPlayer(){return idPlayer;};
        void setLaunchGame(bool launch){launchGame = launch;};
        bool getLaunchGame(){return launchGame;};

        void drawGamePort(sf::RenderTarget& target, sf::RenderStates states) const;
        void setGamePort(int port) { gamePort = port; }
        int getGamePort() const { return gamePort; }   
        TypeGameId getGameType() const { return gameType; }
        void setGameType(TypeGameId type) { gameType = type; }
};
