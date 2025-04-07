#include <SFML/Graphics.hpp>
#include <iostream>

bool isMouseOver(const sf::RectangleShape& button, const sf::Vector2f& mousePos) {
    return button.getGlobalBounds().contains(mousePos);
}

void showMainMenu(sf::RenderWindow& window) {
    sf::Font font;
    font.loadFromFile("src/resources/Codystar-Regular.ttf");

    sf::Text title("Main Menu", font, 60);
    title.setFillColor(sf::Color::White);
    title.setPosition(250, 50);

    sf::RectangleShape gamesButton(sf::Vector2f(350, 60));
    gamesButton.setFillColor(sf::Color::Green);
    gamesButton.setPosition(250, 150);

    sf::Text gamesText("Games", font, 30);
    gamesText.setFillColor(sf::Color::Black);
    gamesText.setPosition(350, 160);

    sf::RectangleShape friendsButton(sf::Vector2f(350, 60));
    friendsButton.setFillColor(sf::Color::Cyan);
    friendsButton.setPosition(250, 250);

    sf::Text friendsText("Friends", font, 30);
    friendsText.setFillColor(sf::Color::Black);
    friendsText.setPosition(340, 260);

    sf::RectangleShape chatButton(sf::Vector2f(350, 60));
    chatButton.setFillColor(sf::Color::Yellow);
    chatButton.setPosition(250, 350);

    sf::Text chatText("Chat", font, 30);
    chatText.setFillColor(sf::Color::Black);
    chatText.setPosition(360, 360);

    sf::RectangleShape leaderboardButton(sf::Vector2f(350, 60));
    leaderboardButton.setFillColor(sf::Color::Magenta);
    leaderboardButton.setPosition(250, 450);

    sf::Text leaderboardText("Leaderboard", font, 30);
    leaderboardText.setFillColor(sf::Color::Black);
    leaderboardText.setPosition(310, 460);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                if (gamesButton.getGlobalBounds().contains(mousePos)) {
                    std::cout << "Games clicked!" << std::endl;
                }
                if (friendsButton.getGlobalBounds().contains(mousePos)) {
                    std::cout << "Friends clicked!" << std::endl;
                }
                if (chatButton.getGlobalBounds().contains(mousePos)) {
                    std::cout << "Chat clicked!" << std::endl;
                }
                if (leaderboardButton.getGlobalBounds().contains(mousePos)) {
                    std::cout << "Leaderboard clicked!" << std::endl;
                }
            }
        }

        window.clear(sf::Color::Black);
        window.draw(title);
        window.draw(gamesButton);
        window.draw(gamesText);
        window.draw(friendsButton);
        window.draw(friendsText);
        window.draw(chatButton);
        window.draw(chatText);
        window.draw(leaderboardButton);
        window.draw(leaderboardText);
        window.display();
    }
}


int main() {
    sf::RenderWindow window(sf::VideoMode(1600, 1200), "Menu");

    sf::Font font;
    if (!font.loadFromFile("src/resources/Codystar-Regular.ttf")) {
        std::cerr << "Erreur chargement police" << std::endl;
        return 1;
    }

    // Titre
    sf::Text title("Tetris Royale", font, 60);
    title.setFillColor(sf::Color::White);
    title.setPosition(250, 50);

    // Bouton "Create Account"
    sf::RectangleShape createAccountButton(sf::Vector2f(350, 60));
    createAccountButton.setFillColor(sf::Color::Blue);
    createAccountButton.setPosition(250, 150);

    sf::Text createAccountText("Create Account", font, 30);
    createAccountText.setFillColor(sf::Color::White);
    createAccountText.setPosition(290, 160);

    // Bouton "Login Account"
    sf::RectangleShape loginAccountButton(sf::Vector2f(350, 60));
    loginAccountButton.setFillColor(sf::Color::Magenta);
    loginAccountButton.setPosition(250, 250);

    sf::Text loginAccountText("Login Account", font, 30);
    loginAccountText.setFillColor(sf::Color::White);
    loginAccountText.setPosition(290, 260);

    // Bouton "Exit"
    sf::RectangleShape exitButton(sf::Vector2f(350, 60));
    exitButton.setFillColor(sf::Color::Red);
    exitButton.setPosition(250, 350);

    sf::Text exitText("Exit", font, 30);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(350, 360);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                if (isMouseOver(createAccountButton, mousePos)) {
                    std::cout << "Create Account clicked!" << std::endl;
                    // ici tu peux appeler ta fonction pour créer un compte
                    // createAccount();
                }
                if (isMouseOver(loginAccountButton, mousePos)) {
                    std::cout << "Login Account clicked!" << std::endl;

                    // vérifier les identifiants (à faire plus tard)
                    // si c’est OK, lancer le menu principal :
                    showMainMenu(window);

                    return 0; // arrêter le programme après le menu principal
                }
                if (isMouseOver(exitButton, mousePos)) {
                    window.close();
                }
            }
        }

        window.clear(sf::Color::Black);
        window.draw(title);
        window.draw(createAccountButton);
        window.draw(createAccountText);
        window.draw(loginAccountButton);
        window.draw(loginAccountText);
        window.draw(exitButton);
        window.draw(exitText);
        window.display();
    }

    return 0;
}
