#pragma once
#include "textButton.hpp"
#include "inputBox.hpp"
<<<<<<< HEAD
#include "screenManager.hpp"
#include "../include/endlessGame.hpp"
#include "../include/serverConst.hpp"

#include <vector>
#include <string>

=======
#include "../include/screenInclude.hpp"
>>>>>>> recovered-masked-password

class AccountScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector; 
        std::vector<InputBox> inputBoxVector;

    public:
        AccountScreen(ScreenManager* screenManager);
        virtual ~AccountScreen();
        void handleEvent(const sf::Event& event);
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
