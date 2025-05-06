#pragma once
#include "screen.hpp"
#include "screenManager.hpp"
#include "button.hpp"
#include "textButton.hpp"

#include <SFML/Network.hpp>
#include <iostream>

#include <thread>

class ListFriendsScreen : public Screen {
public:
    ListFriendsScreen(ScreenManager* screenManager, std::string& currentUsername, sf::TcpSocket& serverDB, sf::RenderWindow& window);
    ~ListFriendsScreen();

    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void onEnter() override;

private:
    std::vector<std::string> fetchFriendsList(const std::string& username, sf::TcpSocket& serverDB);
    void displayFriendsList(sf::RenderWindow& window, const sf::Font& font, std::vector<std::string> friendsList);
    
    ScreenManager* screenManager;
    std::string& currentUsername;
    sf::TcpSocket& serverDB;
    sf::RenderWindow& window;

};
