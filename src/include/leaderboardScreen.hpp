#pragma once
#include "screenInclude.hpp"
#include "screenManager.hpp"
#include "endlessGame.hpp"
#include "serverConst.hpp"
#include "globalState.hpp"
#include <sstream>



class LeaderboardScreen: public Screen{
private:
    std::vector<std::pair<std::string, int>> fetchLeaderboard(sf::TcpSocket& serverDB);
    void displayLeaderboard(sf::RenderWindow& window, const sf::Font& font, const std::vector<std::pair<std::string, int>>& leaderboard);
    ScreenManager* screenManager;
    sf::RenderWindow& window;
    sf::TcpSocket& serverDB;
    
public:
    LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window, sf::TcpSocket& serverDB);
    ~LeaderboardScreen();
    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void onEnter() override;
};

