#pragma once
#include "screenInclude.hpp"


class LeaderboardScreen: public Screen{
    private:
    std::vector<TextButton> buttonVector;
    std::vector<InputBox> inputBoxVector;
    std::vector<std::pair<std::string, int>> leaderboard;

    sf::TcpSocket& serverDB; //Have to store it since it's not a button
    void fetchLD();
    void displayLD(sf::RenderTarget& target, sf::RenderStates states, const std::vector<std::pair<std::string, int>>& leaderboard) const;
    public:
        LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window, sf::TcpSocket& serverDB);
        ~LeaderboardScreen();
        void handleEvent(const sf::Event& event) override;
        //    void update() override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
