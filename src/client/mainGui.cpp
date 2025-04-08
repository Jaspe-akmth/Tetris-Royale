//includes from main
#include <string.h>
#include <ncurses.h>
#include <locale.h>
#include <iostream>
#include <unistd.h>
#include "ncursesw/cursesw.h"
#include <memory>  // For std::unique_ptr
#include<SFML/Network.hpp>
#include <typeinfo>
#include <chrono>
#include <thread>
#include "../include/endlessGame.hpp"
#include "../include/menuManager.hpp"
#include "../include/displayer.hpp"
#include "../include/serverConst.hpp"
#include "../include/gameConst.hpp"
#include <SFML/Graphics.hpp>


bool isMouseOver(const sf::RectangleShape& button, const sf::Vector2f& mousePos) {
    return button.getGlobalBounds().contains(mousePos);
}

void displayFriendsList(const std::vector<std::string>& friendUsernames, sf::RenderWindow& window, sf::Font& font) {
    bool running = true;

    sf::RectangleShape backButton(sf::Vector2f(200, 50));
    backButton.setFillColor(sf::Color::Red);
    backButton.setPosition(700, 700);

    sf::Text backText("Back", font, 24);
    backText.setFillColor(sf::Color::White);
    backText.setPosition(770, 710);

    std::vector<sf::Text> friendTexts;
    for (size_t i = 0; i < friendUsernames.size(); ++i) {
        sf::Text text(friendUsernames[i], font, 28);
        text.setFillColor(sf::Color::White);
        text.setPosition(100, 100 + i * 40);
        friendTexts.push_back(text);
    }

    sf::Text title("Friends List", font, 48);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition(600, 20);

    while (running && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                if (backButton.getGlobalBounds().contains(mousePos)) {
                    running = false; // Quitter l'affichage de la liste
                }
            }
        }

        window.clear(sf::Color::Black);
        window.draw(title);
        for (const auto& text : friendTexts)
            window.draw(text);
        window.draw(backButton);
        window.draw(backText);
        window.display();
    }
}


void handleFriendsList(const std::string& currentUsername, sf::TcpSocket& serverDB, sf::RenderWindow& window, sf::Font& font) {
    sf::Packet packet;
    packet << "Get Friends" << currentUsername;
    serverDB.send(packet);

    sf::Packet responsePacket;
    int attempts = 3;
    while (attempts-- > 0) {
        if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
            break;
        }
    }

    std::vector<std::string> friendsList;
    responsePacket >> friendsList;
    displayFriendsList(friendsList, window, font);
}



void showMainMenu(sf::RenderWindow& window, const std::string& currentUsername, sf::TcpSocket& serverDB, sf::Font& font){
    font.loadFromFile("src/resources/Codystar-Regular.ttf");

    sf::Text title("Main Menu", font, 60);
    title.setFillColor(sf::Color::White);
    title.setPosition(610, 50);

    sf::RectangleShape gamesButton(sf::Vector2f(350, 60));
    gamesButton.setFillColor(sf::Color::Green);
    gamesButton.setPosition(620, 150);

    sf::Text gamesText("Games", font, 30);
    gamesText.setFillColor(sf::Color::Black);
    gamesText.setPosition(730, 160);

    sf::RectangleShape friendsButton(sf::Vector2f(350, 60));
    friendsButton.setFillColor(sf::Color::Cyan);
    friendsButton.setPosition(620, 250);

    sf::Text friendsText("Friends", font, 30);
    friendsText.setFillColor(sf::Color::Black);
    friendsText.setPosition(730, 260);

    sf::RectangleShape chatButton(sf::Vector2f(350, 60));
    chatButton.setFillColor(sf::Color::Yellow);
    chatButton.setPosition(620, 350);

    sf::Text chatText("Chat", font, 30);
    chatText.setFillColor(sf::Color::Black);
    chatText.setPosition(735, 360);

    sf::RectangleShape leaderboardButton(sf::Vector2f(350, 60));
    leaderboardButton.setFillColor(sf::Color::Magenta);
    leaderboardButton.setPosition(620, 450);

    sf::Text leaderboardText("Leaderboard", font, 30);
    leaderboardText.setFillColor(sf::Color::Black);
    leaderboardText.setPosition(690, 460);

    sf::RectangleShape exitButton(sf::Vector2f(350, 60));
    exitButton.setFillColor(sf::Color::Red);
    exitButton.setPosition(620, 550);

    sf::Text exitText("Exit", font, 30);
    exitText.setFillColor(sf::Color::Black);
    exitText.setPosition(750, 560);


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
                if (exitButton.getGlobalBounds().contains(mousePos)) {
                    std::cout << "Exit clicked!" << std::endl;
                    window.close();
                }
                if (isMouseOver(friendsButton, mousePos)) {
                    std::cout << "Friends clicked!" << std::endl;
                    handleFriendsList(currentUsername, serverDB, window, font); // Appel corrigé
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
        window.draw(exitButton);
        window.draw(exitText);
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

    sf::Text title("Tetris Royale", font, 60);
    title.setFillColor(sf::Color::White);
    title.setPosition(580, 50);

    sf::RectangleShape createAccountButton(sf::Vector2f(350, 60));
    createAccountButton.setFillColor(sf::Color(173, 216, 220));
    createAccountButton.setPosition(625, 150);

    sf::Text createAccountText("Create Account", font, 30);
    createAccountText.setFillColor(sf::Color::White);
    createAccountText.setPosition(670, 160);

    sf::RectangleShape loginAccountButton(sf::Vector2f(350, 60));
    loginAccountButton.setFillColor(sf::Color::Magenta);
    loginAccountButton.setPosition(625, 250);

    sf::Text loginAccountText("Login Account", font, 30);
    loginAccountText.setFillColor(sf::Color::White);
    loginAccountText.setPosition(675, 260);

    sf::RectangleShape exitButton(sf::Vector2f(350, 60));
    exitButton.setFillColor(sf::Color::Red);
    exitButton.setPosition(625, 350);

    sf::Text exitText("Exit", font, 30);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(760, 360);

    sf::Text usernameLabel("Username:", font, 24);
    usernameLabel.setFillColor(sf::Color::White);
    usernameLabel.setPosition(475, 450);

    sf::RectangleShape usernameField(sf::Vector2f(300, 40));
    usernameField.setFillColor(sf::Color::White);
    usernameField.setPosition(625, 445);

    sf::Text usernameText("", font, 20);
    usernameText.setFillColor(sf::Color::Black);
    usernameText.setPosition(625, 460);

    sf::Text passwordLabel("Password:", font, 24);
    passwordLabel.setFillColor(sf::Color::White);
    passwordLabel.setPosition(475, 550);

    sf::RectangleShape passwordField(sf::Vector2f(300, 40));
    passwordField.setFillColor(sf::Color::White);
    passwordField.setPosition(625, 545);

    sf::Text passwordText("", font, 20);
    passwordText.setFillColor(sf::Color::Black);
    passwordText.setPosition(625, 550);

    std::string usernameInput = "";
    std::string passwordInput = "";

    sf::TcpSocket serverDB, serverGameController;

    enum class FocusedField { None, Username, Password };
    FocusedField focusedField = FocusedField::None;

    auto sendLoginRequest = [&](const std::string& username, const std::string& password) -> bool {
        if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
            std::cerr << "Erreur de connexion au serveur DB" << std::endl;
            return false;
        }
        sf::Packet packet;
        packet << "Get Account" << username << password;
        serverDB.send(packet);
        packet.clear();
        if (serverDB.receive(packet) == sf::Socket::Done) {
            StatusInternetCode statusCode;
            packet >> statusCode;
            if (statusCode == StatusInternetCode::SUCCESS_OK) {
                serverGameController.connect("127.0.0.1", GAME_CTRL_PORT);
                std::cout << "Login successful!" << std::endl;
                return true;
            } else {
                std::cout << "Login failed." << std::endl;
                return false;
            }
        }
        serverDB.disconnect();
        return false;

    };

    auto sendCreateAccountRequest = [&](const std::string& username, const std::string& password) {
        if (serverDB.connect("127.0.0.1", DB_SERVER_PORT) != sf::Socket::Done) {
            std::cerr << "Erreur de connexion au serveur DB" << std::endl;
            return;
        }
        sf::Packet packet;
        packet << "New Account" << username << password;
        serverDB.send(packet);
        serverDB.disconnect();
    };


    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                if (isMouseOver(usernameField, mousePos)) {
                    focusedField = FocusedField::Username;
                } else if (isMouseOver(passwordField, mousePos)) {
                    focusedField = FocusedField::Password;
                } else {
                    focusedField = FocusedField::None;
                }

                if (isMouseOver(createAccountButton, mousePos)) {
                    std::cout << "Create Account clicked!" << std::endl;
                    sendCreateAccountRequest(usernameInput, passwordInput);

                }
                if (isMouseOver(loginAccountButton, mousePos)) {
                    std::cout << "Login Account clicked!" << std::endl;
                    bool loginSuccess = sendLoginRequest(usernameInput, passwordInput);
                    if (loginSuccess) {
                        showMainMenu(window, usernameInput, serverDB, font);

                    }
                }
                if (isMouseOver(exitButton, mousePos)) {
                    window.close();
                }
            }
            if (event.type == sf::Event::TextEntered && event.text.unicode < 128) {
                char enteredChar = static_cast<char>(event.text.unicode);
                if (enteredChar == '\b') {
                    if (focusedField == FocusedField::Username && !usernameInput.empty()) {
                        usernameInput.pop_back();
                    } else if (focusedField == FocusedField::Password && !passwordInput.empty()) {
                        passwordInput.pop_back();
                    }
                } else if (enteredChar != '\r') {
                    if (focusedField == FocusedField::Username) {
                        usernameInput += enteredChar;
                    } else if (focusedField == FocusedField::Password) {
                        passwordInput += enteredChar;
                    }
                }
            }

            usernameText.setString(usernameInput);
            passwordText.setString(passwordInput);
        }

        window.clear(sf::Color::Black);
        window.draw(title);
        window.draw(createAccountButton);
        window.draw(createAccountText);
        window.draw(loginAccountButton);
        window.draw(loginAccountText);
        window.draw(exitButton);
        window.draw(exitText);
        window.draw(usernameLabel);
        window.draw(usernameField);
        window.draw(usernameText);
        window.draw(passwordLabel);
        window.draw(passwordField);
        window.draw(passwordText);
        window.display();
    }

    return 0;
}
