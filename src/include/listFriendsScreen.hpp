#pragma once
#include "screen.hpp"
#include "screenManager.hpp"
#include "button.hpp"
#include "textButton.hpp"
#include <SFML/Network.hpp>
#include <iostream>

class ListFriendsScreen : public Screen {
public:
    ListFriendsScreen(ScreenManager* screenManager, const std::string& username, sf::TcpSocket& serverDB);
    ~ListFriendsScreen();

    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    ScreenManager* screenManager;
    std::string currentUsername;
    sf::TcpSocket& serverDB;

    std::vector<sf::Text> friendTexts;
    std::vector<TextButton> buttonVector;
    sf::Font font;

    void fetchFriendsList();
};
