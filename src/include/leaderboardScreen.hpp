#pragma once
#include "screenInclude.hpp"
#include "screenManager.hpp"
#include "serverConst.hpp"
#include "globalState.hpp"
#include <sstream>



class LeaderboardScreen: public Screen{
private:
    std::vector<std::pair<std::string, int>> fetchLeaderboard(sf::TcpSocket& serverDB);
    void displayLeaderboard(sf::RenderTarget& target, sf::RenderStates states, const std::vector<std::pair<std::string, int>>& leaderboard) const;

    ScreenManager* screenManager;
    sf::TcpSocket& serverDB;
    sf::RenderWindow& window;

    std::vector<std::pair<std::string, int>> leaderboard;
    int highlighted;

    mutable std::vector<sf::Text> lines;
    mutable std::vector<sf::FloatRect> bounds;
public:
    LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window, sf::TcpSocket& serverDB);
    ~LeaderboardScreen();
    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

