#pragma once
#include "screenInclude.hpp"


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
};
