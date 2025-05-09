<<<<<<< HEAD
#pragma once

#include "screen.hpp"
#include "screenManager.hpp"
#include "textButton.hpp"
#include "globalState.hpp"
#include <SFML/Network.hpp>
#include <vector>

/**
 * @class MainScreen
 * @brief Represents the main screen of the application.
 * 
 * This class manages the user interface and interactions for the main screen,
 * including buttons and navigation to other screens. It inherits from the base `Screen` class.
 */
class MainScreen : public Screen {
    private:
        /**
         * @brief A vector of buttons displayed on the main screen.
         */
        std::vector<TextButton> buttonVector;

        /**
         * @brief The font used for rendering text on the main screen.
         */
        sf::Font font;

    public:
        /**
         * @brief Constructs a MainScreen object.
         * 
         * @param screenManager Pointer to the screen manager for handling screen transitions.
         * @param serverGameController Reference to the game controller server socket.
         * @param serverDB Reference to the database server socket.
         */
        MainScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& serverDB);

        /**
         * @brief Destructor for the MainScreen class.
         */
        ~MainScreen();

        /**
         * @brief Handles user input events.
         * 
         * This function processes events such as mouse clicks or keyboard input
         * to interact with the main screen's elements.
         * 
         * @param event The SFML event to handle.
         */
        void handleEvent(const sf::Event& event) override;

        /**
         * @brief Draws the main screen's elements to the target.
         * 
         * This function is responsible for rendering the main screen's UI components
         * to the specified render target.
         * 
         * @param target The render target to draw to.
         * @param states The render states to apply during drawing.
         */
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
=======
#pragma once

#include "screen.hpp"
#include "screenManager.hpp"
#include "textButton.hpp"
#include "globalState.hpp"
#include <SFML/Network.hpp>

class MainScreen:public Screen{
    std::vector<TextButton> buttonVector;
    sf::Font font;
    public:
    MainScreen(ScreenManager* screenManager, sf::TcpSocket& serverGameController, sf::TcpSocket& serverDB);
    ~MainScreen();

    void handleEvent(const sf::Event& event) override;
//    void update() override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
>>>>>>> main
