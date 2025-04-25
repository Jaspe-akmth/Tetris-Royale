#pragma once
#include "screenInclude.hpp"


class SendChatMenuScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector; 
        std::vector<InputBox> inputBoxVector;
    public:
        SendChatMenuScreen(ScreenManager* screenManager);
        ~SendChatMenuScreen();
        void handleEvent(const sf::Event& event) override;
        //    void update() override;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
