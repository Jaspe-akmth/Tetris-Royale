#include <SFML/Graphics.hpp>
#include <iostream>

bool isMouseOver(const sf::RectangleShape& button, const sf::Vector2f& mousePos) {
    return button.getGlobalBounds().contains(mousePos);
}

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Tetraminos - Menu");

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {  // Assure-toi d’avoir une police dans le dossier
        std::cerr << "Erreur chargement police" << std::endl;
        return 1;
    }

    // Titre
    sf::Text title("Tetraminos", font, 60);
    title.setFillColor(sf::Color::White);
    title.setPosition(250, 50);

    // Bouton "Jouer"
    sf::RectangleShape playButton(sf::Vector2f(300, 60));
    playButton.setFillColor(sf::Color::Blue);
    playButton.setPosition(250, 200);

    sf::Text playText("Jouer", font, 30);
    playText.setFillColor(sf::Color::White);
    playText.setPosition(350, 210);

    // Bouton "Quitter"
    sf::RectangleShape quitButton(sf::Vector2f(300, 60));
    quitButton.setFillColor(sf::Color::Red);
    quitButton.setPosition(250, 300);

    sf::Text quitText("Quitter", font, 30);
    quitText.setFillColor(sf::Color::White);
    quitText.setPosition(340, 310);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                if (isMouseOver(playButton, mousePos)) {
                    std::cout << "Lancement du jeu Tetraminos..." << std::endl;
                    // ici tu peux appeler ta fonction pour lancer le jeu
                    // launchGame();
                }
                if (isMouseOver(quitButton, mousePos)) {
                    window.close();
                }
            }
        }

        window.clear(sf::Color::Black);
        window.draw(title);
        window.draw(playButton);
        window.draw(playText);
        window.draw(quitButton);
        window.draw(quitText);
        window.display();
    }

    return 0;
}