#pragma once 

#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <vector>
#include <string>
#include "serverConst.hpp"
#include "screenInclude.hpp"
#include "textButton.hpp"

// Déclaration de la fonction matchmaking
class MatchmakingGui: public Screen{
    private:
        sf::TcpSocket gameServer;
        //sf::TcpSocket serverDB;
        //std::string username;
        std::string listNameOfPlayers;
        std::string listNameOfObservers;
        std::vector<TextButton> buttonVector; 
        sf::Packet packet;
        //int idPlayer;
        //int nbPlayer;
        
    public: 
        MatchmakingGui(ScreenManager* screenManager, sf::TcpSocket& serverGame, sf::Packet& packet);
        ~MatchmakingGui();
        void matchmaking(sf::RenderWindow& window);
        void retrieveListOfPlayersAndObserversNames(sf::TcpSocket& serverGame, sf::Packet& packet);
        void handleEvent(const sf::Event& event) override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};

//void matchmaking(sf::RenderWindow& window, std::string username, sf::TcpSocket& gameServer, sf::TcpSocket& serverDB);

