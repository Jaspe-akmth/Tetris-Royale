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
        sf::TcpSocket* gameServer = nullptr;
        //sf::TcpSocket serverDB;
        //std::string username;
        std::string listNameOfPlayers;
        std::string listNameOfObservers;
        std::vector<TextButton> buttonVector; 
        sf::Packet packet;
        //int idPlayer;
        //int nbPlayer;
        
    public: 
        MatchmakingScreen(ScreenManager* screenManager, sf::TcpSocket& serverGame, sf::RenderWindow& window);
        ~MatchmakingScreen();
        void retrieveListOfPlayersAndObserversNames(ScreenManager* screenManager);
        //void connectToServerGame(sf::TcpSocket& serverGameController, sf::TcpSocket& gameServer, ScreenManager* screenManager, sf::Packet& packet, bool isPlayer);
        void handleEvent(const sf::Event& event) override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
        void setGameServer(sf::TcpSocket* newGameServer){
            gameServer = newGameServer;
        }
};

//void matchmaking(sf::RenderWindow& window, std::string username, sf::TcpSocket& gameServer, sf::TcpSocket& serverDB);

