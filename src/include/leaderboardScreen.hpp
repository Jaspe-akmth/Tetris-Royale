#pragma once
#include "screenInclude.hpp"
#include "screenManager.hpp"
#include "../include/endlessGame.hpp"
#include "../include/serverConst.hpp"
#include <sstream>



class LeaderboardScreen: public Screen{
    private:
    std::vector<TextButton> buttonVector;
    std::vector<InputBox> inputBoxVector; 
    public:
        LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window);
        ~LeaderboardScreen();
        void handleEvent(const sf::Event& event) override;
        //    void update() override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
        static void displayLeaderboardGUI(sf::RenderWindow& window, const sf::Font& font, const std::vector<std::pair<std::string, int>>& leaderboard);

    };
