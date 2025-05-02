#include "screenInclude.hpp"

class JoinGameScreen: public Screen{
    private:
        std::vector<TextButton> buttonVector;
        std::vector<InputBox> inputBoxVector;
    public:
        JoinGameScreen(ScreenManager* screenManager);
        ~JoinGameScreen();
        void draw(sf::RenderTarget& target, sf::RenderStates states) const;
        void handleEvent(const sf::Event& event);
};