#include <SFML/Graphics.hpp>
#include <iostream>

bool isMouseOver(const sf::RectangleShape& button, const sf::Vector2f& mousePos) {
    return button.getGlobalBounds().contains(mousePos);
}

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Tetris Royale - Menu");

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {  // Assure-toi d’avoir une police dans le dossier
        std::cerr << "Erreur chargement police" << std::endl;
        return 1;
    }

    // Titre
    sf::Text title("Tetris Royale", font, 60);
    title.setFillColor(sf::Color::White);
    title.setPosition(250, 50);

    // Bouton "Create Account"
    sf::RectangleShape createAccountButton(sf::Vector2f(300, 60));
    createAccountButton.setFillColor(sf::Color::Green);
    createAccountButton.setPosition(250, 150);

    sf::Text createAccountText("Create Account", font, 30);
    createAccountText.setFillColor(sf::Color::White);
    createAccountText.setPosition(290, 160);

    // Bouton "Login Account"
    sf::RectangleShape loginAccountButton(sf::Vector2f(300, 60));
    loginAccountButton.setFillColor(sf::Color::Yellow);
    loginAccountButton.setPosition(250, 250);

    sf::Text loginAccountText("Login Account", font, 30);
    loginAccountText.setFillColor(sf::Color::White);
    loginAccountText.setPosition(290, 260);

    // Bouton "Exit"
    sf::RectangleShape exitButton(sf::Vector2f(300, 60));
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
                    // ici tu peux appeler ta fonction pour se connecter
                    // loginAccount();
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
