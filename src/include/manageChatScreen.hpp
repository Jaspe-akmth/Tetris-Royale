#pragma once
#include "screenInclude.hpp"


class ManageChatScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector; 
        std::vector<InputBox> inputBoxVector;
    public:
        ManageChatScreen(ScreenManager* screenManager);
        ~ManageChatScreen();
        void handleEvent(const sf::Event& event) override;
        //    void update() override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};