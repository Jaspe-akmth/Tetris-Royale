#include "../include/gameScreen.hpp"
#include <iostream>

GameScreen::GameScreen(ScreenManager* screenManager): Screen(screenManager){
    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")) {}
    // test
    message.setFont(font);
    message.setString("Je suis en jeu");
    message.setCharacterSize(30);
    message.setFillColor(sf::Color::White);
    message.setPosition(100, 100);
}

GameScreen::~GameScreen() {}

void GameScreen::handleEvent(const sf::Event& event) {
    // Gérer les event ici
}

void GameScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(message, states);
}