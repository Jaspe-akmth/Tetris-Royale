#include <locale.h>
#include <iostream>
#include <memory>
#include<SFML/Network.hpp>
#include "../include/endlessGame.hpp"
#include "../include/serverConst.hpp"
#include <SFML/Graphics.hpp>
#include <sstream>
#include <chrono>
#include <thread>
#include <atomic>

int chatScrollOffset = 0;
const int chatMaxLines = 12;

void displayMiniChat(sf::RenderWindow& window, sf::Font& font, const std::vector<std::pair<std::string, std::string>>& chatHistory, std::string& chatMessage, sf::FloatRect& sendButtonBounds)
{

    sf::Vector2f chatPos(20, 150);
    sf::Vector2f chatSize(250, 300);
    float textMargin = 10.0f;
    float lineSpacing = 20.0f;
    float maxTextWidth = chatSize.x - 2 * textMargin;

    sf::RectangleShape chatBox(chatSize);
    chatBox.setFillColor(sf::Color(50, 50, 50, 200));
    chatBox.setPosition(chatPos);

    sf::Text title("Chat", font, 24);
    title.setFillColor(sf::Color::White);
    title.setPosition(chatPos.x + 10, chatPos.y + 10);

    window.draw(chatBox);
    window.draw(title);

    // Load up and down arrosw
    sf::Texture upArrowTexture;
    if (!upArrowTexture.loadFromFile("src/resources/icons/up_arrow.png")) {
        std::cerr << "Error loading up arrow texture!" << std::endl;
        return;
    }

    sf::Texture downArrowTexture;
    if (!downArrowTexture.loadFromFile("src/resources/icons/down_arrow.png")) {
        std::cerr << "Error loading down arrow texture!" << std::endl;
        return;
    }

    // Create sprites for the arrow icons
    sf::Sprite upArrowSprite(upArrowTexture);
    sf::Sprite downArrowSprite(downArrowTexture);

    const float arrowTargetSize = 16.0f;

    // Scale arrows
    sf::Vector2u upSize = upArrowTexture.getSize();
    upArrowSprite.setScale(arrowTargetSize / upSize.x, arrowTargetSize / upSize.y);

    sf::Vector2u downSize = downArrowTexture.getSize();
    downArrowSprite.setScale(arrowTargetSize / downSize.x, arrowTargetSize / downSize.y);

    // Get bounds after scaling
    sf::FloatRect upBounds = upArrowSprite.getGlobalBounds();
    sf::FloatRect downBounds = downArrowSprite.getGlobalBounds();

    upArrowSprite.setPosition(chatPos.x + chatSize.x - upBounds.width - 5, chatPos.y + 10);
    downArrowSprite.setPosition(chatPos.x + chatSize.x - downBounds.width - 5, chatPos.y + chatSize.y - downBounds.height - 10);

    // Add backgrounds behind the arrows
    sf::RectangleShape upBg(sf::Vector2f(upBounds.width + 6, upBounds.height + 6));
    upBg.setFillColor(sf::Color(60, 60, 60));
    upBg.setPosition(upArrowSprite.getPosition().x - 3, upArrowSprite.getPosition().y - 3);

    sf::RectangleShape downBg(sf::Vector2f(downBounds.width + 6, downBounds.height + 6));
    downBg.setFillColor(sf::Color(60, 60, 60));
    downBg.setPosition(downArrowSprite.getPosition().x - 3, downArrowSprite.getPosition().y - 3);

    window.draw(upBg);
    window.draw(upArrowSprite);
    window.draw(downBg);
    window.draw(downArrowSprite);

    // Display messages (now with word wrapping; will not go beyond chat window width)
    int chatSizeVal = static_cast<int>(chatHistory.size());
    int maxOffset = std::max(0, chatSizeVal - chatMaxLines);
    int startLine = std::max(0, std::min(chatSizeVal - chatMaxLines, maxOffset - chatScrollOffset));

    int yOffset = chatPos.y + 40;
    sf::Text messageText("", font, 16);
    messageText.setFillColor(sf::Color::White);

    for (int i = startLine; i < chatSizeVal && yOffset < chatPos.y + chatSize.y - 10; ++i)
    {
        const auto& [user, msg] = chatHistory[i];
        std::string line = user + ": " + msg;

        std::istringstream iss(line);
        std::string word;
        std::string currentLine;

        while (iss >> word)
        {
            std::string testLine = currentLine.empty() ? word : currentLine + " " + word;
            messageText.setString(testLine);
            if (messageText.getLocalBounds().width > maxTextWidth)
            {
                messageText.setString(currentLine);
                messageText.setPosition(chatPos.x + textMargin, yOffset);
                window.draw(messageText);
                yOffset += lineSpacing;

                currentLine = word;
            }
            else
            {
                currentLine = testLine;
            }
        }

        // Draw any remaining text
        if (!currentLine.empty() && yOffset < chatPos.y + chatSize.y - 10)
        {
            messageText.setString(currentLine);
            messageText.setPosition(chatPos.x + textMargin, yOffset);
            window.draw(messageText);
            yOffset += lineSpacing;
        }
    }

    // Input box
	sf::Vector2f inputBoxSize(chatSize.x - 70, 30);
	sf::Vector2f inputBoxPos(chatPos.x, chatPos.y + chatSize.y + 10);

	sf::RectangleShape inputBox(inputBoxSize);
	inputBox.setFillColor(sf::Color(220, 220, 220));
	inputBox.setPosition(inputBoxPos);

	sf::Text inputText(chatMessage, font, 16);
	inputText.setFillColor(sf::Color::Black);
	inputText.setPosition(inputBoxPos.x + 5, inputBoxPos.y + 5);

	// Send button
	sf::RectangleShape sendButton(sf::Vector2f(60, 30));
	sendButton.setFillColor(sf::Color(152, 251, 152));
	sendButton.setPosition(inputBoxPos.x + inputBoxSize.x + 10, inputBoxPos.y);

	sf::Text sendText("Send", font, 16);
	sendText.setFillColor(sf::Color::Black);
	sendText.setPosition(sendButton.getPosition().x + 5, sendButton.getPosition().y + 5);

	window.draw(inputBox);
	window.draw(inputText);
	window.draw(sendButton);
	window.draw(sendText);

	sendButtonBounds = sendButton.getGlobalBounds();
}

void fetchChatMessages(sf::TcpSocket& serverDB, std::atomic<bool>& running, std::vector<std::pair<std::string, std::string>>& chatHistory){
    while (running)
    {
        sf::Packet getPacket;
        getPacket << "Get Chat";
        serverDB.send(getPacket);

        sf::Packet responsePacket;
        if (serverDB.receive(responsePacket) == sf::Socket::Done)
        {
            sf::Uint32 messageCount;
            responsePacket >> messageCount;

            std::vector<std::pair<std::string, std::string>> newHistory;
            for (sf::Uint32 i = 0; i < messageCount; ++i)
            {
                std::string username, message;
                responsePacket >> username >> message;
                newHistory.emplace_back(username, message);
            }

            // Update chat history only if there are new messages
            if (newHistory != chatHistory)
            {
                chatHistory = newHistory;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));  // Fetch messages every second
    }
}

bool isMouseOver(const sf::RectangleShape& button, const sf::Vector2f& mousePos) {
    return button.getGlobalBounds().contains(mousePos);
}

std::string manageChatForm(sf::RenderWindow& window, sf::Font& font) {
    std::string message;
    bool isSubmitted = false;

    // Création du champ de texte
    sf::RectangleShape inputBox(sf::Vector2f(300, 40));
    inputBox.setFillColor(sf::Color(220, 220, 220));
    inputBox.setPosition(650, 300);

    sf::Text inputText("", font, 24);
    inputText.setFillColor(sf::Color::Black);
    inputText.setPosition(655, 305);

    sf::Text label("Enter your message :", font, 24);
    label.setFillColor(sf::Color::White);
    label.setPosition(650, 260);

    // Création du bouton pour envoyer le message
    sf::RectangleShape sendButton(sf::Vector2f(200, 50));
    sendButton.setFillColor(sf::Color(152, 251, 152));
    sendButton.setPosition(650, 380);

    sf::Text sendText("Send", font, 24);
    sendText.setFillColor(sf::Color::Black);
    sendText.setPosition(725, 393);

    while (window.isOpen() && !isSubmitted) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode < 128) {
                    char enteredChar = static_cast<char>(event.text.unicode);
                    if (enteredChar == '\b' && !message.empty()) {
                        message.pop_back();
                    } else if (enteredChar != '\b') {
                        message += enteredChar;
                    }
                    inputText.setString(message);
                }
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (sendButton.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    isSubmitted = true;
                }
            }
        }

        window.clear(sf::Color::Black);

        window.draw(label);
        window.draw(inputBox);
        window.draw(inputText);
        window.draw(sendButton);
        window.draw(sendText);

        window.display();
    }

    return message; // Renvoie le message entrée
}

void displayFriendsList(const std::vector<std::string>& friendUsernames, sf::RenderWindow& window, sf::Font& font) {
    bool running = true;

    sf::RectangleShape backButton(sf::Vector2f(200, 50));
    backButton.setFillColor(sf::Color(255, 105, 97));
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

    sf::Text title("~ Friends List ~", font, 48);
    title.setFillColor(sf::Color(173, 216, 230));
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

std::string manageFriendsForm(sf::RenderWindow& window, sf::Font& font) {
    std::string username;
    bool isSubmitted = false;

    // Création du champ de texte
    sf::RectangleShape inputBox(sf::Vector2f(300, 40));
    inputBox.setFillColor(sf::Color(220, 220, 220));
    inputBox.setPosition(650, 300);

    sf::Text inputText("", font, 24);
    inputText.setFillColor(sf::Color::Black);
    inputText.setPosition(655, 305);

    sf::Text label("Enter your friend's username :", font, 24);
    label.setFillColor(sf::Color::White);
    label.setPosition(650, 260);

    // Création du bouton pour soumettre
    sf::RectangleShape submitButton(sf::Vector2f(200, 50));
    submitButton.setFillColor(sf::Color(152, 251, 152));
    submitButton.setPosition(650, 380);

    sf::Text submitText("Submit", font, 24);
    submitText.setFillColor(sf::Color::Black);
    submitText.setPosition(725, 395);

    while (window.isOpen() && !isSubmitted) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode < 128) {
                    char enteredChar = static_cast<char>(event.text.unicode);
                    if (enteredChar == '\b' && !username.empty()) {
                        username.pop_back(); // Backspace
                    } else if (enteredChar != '\b') {
                        username += enteredChar; // Ajout des caractères
                    }
                    inputText.setString(username); // Met à jour le texte affiché
                }
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (submitButton.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    isSubmitted = true; // Soumettre le nom d'ami
                }
            }
        }

        window.clear(sf::Color::Black);

        // Dessiner le formulaire
        window.draw(label);
        window.draw(inputBox);
        window.draw(inputText);
        window.draw(submitButton);
        window.draw(submitText);

        window.display();
    }

    return username; // Renvoie le nom d'utilisateur entré
}

void displayMessage(sf::RenderWindow& window, const std::string& message, sf::Font& font) {
    // Création de la fenêtre de message
    int maxX = window.getSize().x;
    int maxY = window.getSize().y;
    int width = std::min(400, maxX - 50);
    int height = 150;

    int startX = (maxX - width) / 2;
    int startY = (maxY - height) / 2;

    sf::RectangleShape messageBox(sf::Vector2f(width, height));
    messageBox.setFillColor(sf::Color(0, 0, 0, 150)); // Fenêtre semi-transparente
    messageBox.setPosition(startX, startY);

    sf::Text messageText(message, font, 24);
    messageText.setFillColor(sf::Color::White);
    messageText.setPosition(startX + 20, startY + 20);

    // Affichage du message
    window.clear(sf::Color::Black);
    window.draw(messageBox);
    window.draw(messageText);
    window.display();

    // Attendre quelques secondes avant de fermer le message
    sf::Clock clock;
    while (clock.getElapsedTime().asSeconds() < 3) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }
    }
}

std::string manageDeleteFriendForm(sf::RenderWindow& window, sf::Font& font) {
    std::string username;
    bool isSubmitted = false;

    // Création du champ de texte
    sf::RectangleShape inputBox(sf::Vector2f(300, 40));
    inputBox.setFillColor(sf::Color(220, 220, 220));
    inputBox.setPosition(650, 300);

    sf::Text inputText("", font, 24);
    inputText.setFillColor(sf::Color::Black);
    inputText.setPosition(655, 305);

    sf::Text label("Enter the username to delete :", font, 24);
    label.setFillColor(sf::Color::White);
    label.setPosition(650, 260);

    // Création du bouton pour soumettre
    sf::RectangleShape submitButton(sf::Vector2f(200, 50));
    submitButton.setFillColor(sf::Color(255, 165, 0));
    submitButton.setPosition(650, 380);

    sf::Text submitText("Delete", font, 24);
    submitText.setFillColor(sf::Color::Black);
    submitText.setPosition(725, 395);

    while (window.isOpen() && !isSubmitted) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode < 128) {
                    char enteredChar = static_cast<char>(event.text.unicode);
                    if (enteredChar == '\b' && !username.empty()) {
                        username.pop_back(); // Backspace
                    } else if (enteredChar != '\b') {
                        username += enteredChar; // Ajout des caractères
                    }
                    inputText.setString(username); // Met à jour le texte affiché
                }
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                if (submitButton.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    isSubmitted = true; // Soumettre le nom d'ami à supprimer
                }
            }
        }

        window.clear(sf::Color::Black);

        // Dessiner le formulaire
        window.draw(label);
        window.draw(inputBox);
        window.draw(inputText);
        window.draw(submitButton);
        window.draw(submitText);

        window.display();
    }

    return username; // Renvoie le nom d'utilisateur à supprimer
}

void displayLeaderboardGUI(sf::RenderWindow& window, sf::Font& font, const std::vector<std::pair<std::string, int>>& leaderboard) {
    sf::RenderTexture renderTex;
    renderTex.create(window.getSize().x, window.getSize().y);
    renderTex.clear(sf::Color::Black);

    // Titre
    sf::Text title("=== Leaderboard ===", font, 50);
    title.setFillColor(sf::Color::White);
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);
    renderTex.draw(title);

    // Affichage des entrées du leaderboard
    float yOffset = 150;
    int rank = 1;
    for (const auto& entry : leaderboard) {
        sf::Text line;
        line.setFont(font);
        line.setCharacterSize(28);
        line.setFillColor(sf::Color(255, 255, 204));

        std::ostringstream oss;
        oss << rank++ << ". " << entry.first << " : " << entry.second;
        line.setString(oss.str());
        line.setPosition(window.getSize().x / 2.f - line.getLocalBounds().width / 2.f, yOffset);
        yOffset += 40;

        renderTex.draw(line);
    }

    // Message de sortie
    sf::Text exitText("Press any key to leave...", font, 24);
    exitText.setFillColor(sf::Color(200, 200, 200));
    exitText.setPosition(window.getSize().x / 2.f - exitText.getLocalBounds().width / 2.f, yOffset + 40);
    renderTex.draw(exitText);

    renderTex.display();
    sf::Sprite sprite(renderTex.getTexture());

    // Boucle d'attente
    bool wait = true;
    while (wait && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            else if (event.type == sf::Event::MouseButtonPressed || event.type == sf::Event::KeyPressed)
                wait = false;
        }

        window.clear();
        window.draw(sprite);
        window.display();
    }
}


void showMainMenu(sf::RenderWindow& window, const std::string& currentUsername, sf::TcpSocket& serverDB, sf::Font& font, std::vector<std::pair<std::string, std::string>>& chatHistory) {
    sf::Text title("Main Menu", font, 60);
    title.setFillColor(sf::Color::White);
    title.setPosition(610, 50);

    // Boutons principaux
    sf::RectangleShape gamesButton(sf::Vector2f(350, 60));
    gamesButton.setFillColor(sf::Color(173, 216, 230));
    gamesButton.setPosition(620, 150);
    sf::Text gamesText("Games", font, 30);
    gamesText.setFillColor(sf::Color::Black);
    gamesText.setPosition(730, 160);

    sf::RectangleShape friendsButton(sf::Vector2f(350, 60));
    friendsButton.setFillColor(sf::Color(152, 251, 152));
    friendsButton.setPosition(620, 250);
    sf::Text friendsText("Friends", font, 30);
    friendsText.setFillColor(sf::Color::Black);
    friendsText.setPosition(730, 260);

    sf::RectangleShape sendChatButton(sf::Vector2f(350, 60));
    sendChatButton.setFillColor(sf::Color(255, 255, 204));
    sendChatButton.setPosition(620, 350);
    sf::Text sendChatText("Send Chat", font, 30);
    sendChatText.setFillColor(sf::Color::Black);
    sendChatText.setPosition(708, 363);

    sf::RectangleShape leaderboardButton(sf::Vector2f(350, 60));
    leaderboardButton.setFillColor(sf::Color(255, 182, 193));
    leaderboardButton.setPosition(620, 450);
    sf::Text leaderboardText("Leaderboard", font, 30);
    leaderboardText.setFillColor(sf::Color::Black);
    leaderboardText.setPosition(690, 460);

    sf::RectangleShape exitButton(sf::Vector2f(350, 60));
    exitButton.setFillColor(sf::Color(255, 105, 97));
    exitButton.setPosition(620, 550);
    sf::Text exitText("Exit", font, 30);
    exitText.setFillColor(sf::Color::Black);
    exitText.setPosition(750, 560);

    // Boutons "Back"
    sf::RectangleShape backButton(sf::Vector2f(200, 50));
    backButton.setFillColor(sf::Color(180, 180, 180));
    backButton.setPosition(700, 550);
    sf::Text backText("Back", font, 24);
    backText.setFillColor(sf::Color::Black);
    backText.setPosition(770, 560);

    // Sous-menu Friends
    sf::RectangleShape addFriendButton(sf::Vector2f(300, 50));
    addFriendButton.setFillColor(sf::Color(200, 230, 255));
    addFriendButton.setPosition(650, 330);
    sf::Text addFriendText("Add Friend", font, 24);
    addFriendText.setFillColor(sf::Color::Black);
    addFriendText.setPosition(730, 340);

    sf::RectangleShape deleteFriendButton(sf::Vector2f(300, 50));
    deleteFriendButton.setFillColor(sf::Color(255, 200, 200));
    deleteFriendButton.setPosition(650, 400);
    sf::Text deleteFriendText("Delete Friend", font, 24);
    deleteFriendText.setFillColor(sf::Color::Black);
    deleteFriendText.setPosition(715, 410);

    sf::RectangleShape listFriendsButton(sf::Vector2f(300, 50));
    listFriendsButton.setFillColor(sf::Color(220, 255, 220));
    listFriendsButton.setPosition(650, 470);
    sf::Text listFriendsText("Friends List", font, 24);
    listFriendsText.setFillColor(sf::Color::Black);
    listFriendsText.setPosition(730, 480);

    // Sous-menu Games
    sf::RectangleShape createGameButton(sf::Vector2f(300, 50));
    createGameButton.setFillColor(sf::Color(220, 220, 255));
    createGameButton.setPosition(650, 330);
    sf::Text createGameText("Create Game", font, 24);
    createGameText.setFillColor(sf::Color::Black);
    createGameText.setPosition(720, 340);

    sf::RectangleShape joinGameButton(sf::Vector2f(300, 50));
    joinGameButton.setFillColor(sf::Color(255, 255, 220));
    joinGameButton.setPosition(650, 400);
    sf::Text joinGameText("Join Game", font, 24);
    joinGameText.setFillColor(sf::Color::Black);
    joinGameText.setPosition(735, 410);

    // menu mode de jeu
    sf::RectangleShape endlessButton(sf::Vector2f(350, 60));
    endlessButton.setFillColor(sf::Color(255, 223, 186));
    endlessButton.setPosition(620, 150);
    sf::Text endlessText("Endless", font, 30);
    endlessText.setFillColor(sf::Color::Black);
    endlessText.setPosition(735, 160);

    sf::RectangleShape classicButton(sf::Vector2f(350, 60));
    classicButton.setFillColor(sf::Color(173, 216, 230));
    classicButton.setPosition(620, 250);
    sf::Text classicText("Classic", font, 30);
    classicText.setFillColor(sf::Color::Black);
    classicText.setPosition(735, 260);

    sf::RectangleShape duelButton(sf::Vector2f(350, 60));
    duelButton.setFillColor(sf::Color(204, 255, 204));
    duelButton.setPosition(620, 350);
    sf::Text duelText("Duel", font, 30);
    duelText.setFillColor(sf::Color::Black);
    duelText.setPosition(735, 360);

    sf::RectangleShape royalButton(sf::Vector2f(350, 60));
    royalButton.setFillColor(sf::Color(255, 182, 193));
    royalButton.setPosition(620, 450);
    sf::Text royalText("Royal", font, 30);
    royalText.setFillColor(sf::Color::Black);
    royalText.setPosition(735, 460);

    bool inFriendsMenu = false;
    bool inGamesMenu = false;
    bool inLeaderboardMenu = false;
    bool inSendChatMenu = false;
    bool inCreateGameMenu = false;

    std::string chatMessage;
    sf::FloatRect sendButtonBounds;

    while (window.isOpen()) {
        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::TextEntered)
        	{
            	if (event.text.unicode == 8) { // Backspace
                	if (!chatMessage.empty()) chatMessage.pop_back();
            	}
            	else if (event.text.unicode < 128 && event.text.unicode != '\r') {
                	chatMessage += static_cast<char>(event.text.unicode);
            	}
        	}

            if (event.type == sf::Event::MouseButtonPressed &&
            	event.mouseButton.button == sf::Mouse::Left)
        	{
            	sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
            	if (sendButtonBounds.contains(mousePos))
            	{
                  if (!chatMessage.empty()) {
                  	sf::Packet sendPacket;
                    sendPacket << "Send Chat" << chatMessage << currentUsername;
                    serverDB.send(sendPacket);

                    sf::Packet receivePacket;
                    if (serverDB.receive(receivePacket) == sf::Socket::Done) {
                    	StatusInternetCode status;
                        receivePacket >> status;
                        if (status == StatusInternetCode::SUCCESS_OK) {
                          	std::cerr << "Message successfully sent!" << std::endl;
                        } else {
                          	std::cerr << "An error occurred. Message could not be sent" << std::endl;
                          }
                        }
                    }
                	chatMessage.clear();
            	}
        	}

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                sf::FloatRect upButtonBounds(245, 160, 20, 20);
                sf::FloatRect downButtonBounds(245, 420, 20, 20);

                if (upButtonBounds.contains(mousePos)) {
                    if (chatScrollOffset < static_cast<int>(chatHistory.size()) - chatMaxLines) {
                        chatScrollOffset++;
                    }
                }
                if (downButtonBounds.contains(mousePos)) {
                    if (chatScrollOffset > 0) {
                        chatScrollOffset--;
                    }
                }

                if (!inFriendsMenu && !inGamesMenu && !inLeaderboardMenu && !inSendChatMenu) {
                    if (gamesButton.getGlobalBounds().contains(mousePos)) {
                        inGamesMenu = true;
                    }
                    if (friendsButton.getGlobalBounds().contains(mousePos)) {
                        inFriendsMenu = true;
                    }
                    if (sendChatButton.getGlobalBounds().contains(mousePos)) {
                        inSendChatMenu = true;
                    }
                    if (leaderboardButton.getGlobalBounds().contains(mousePos)) {
                        inLeaderboardMenu = true;
                    }
                    if (exitButton.getGlobalBounds().contains(mousePos)) {
                        window.close();
                    }
                } else {
                    if (backButton.getGlobalBounds().contains(mousePos)) {
                        inFriendsMenu = inGamesMenu = inLeaderboardMenu = inSendChatMenu = false;
                    }

                    if (inFriendsMenu) {
                        if (addFriendButton.getGlobalBounds().contains(mousePos)) {
                            std::string friendUsername = manageFriendsForm(window, font); // Récupérer le nom d'utilisateur
                            if (!friendUsername.empty()) {
                                sf::Packet friendPacket;
                                friendPacket << "New Friend" << currentUsername << friendUsername;
                                serverDB.send(friendPacket);
                                friendPacket.clear();

                                if (serverDB.receive(friendPacket) == sf::Socket::Done) {
                                    StatusInternetCode status;
                                    friendPacket >> status;
                                    if (status == StatusInternetCode::SUCCESS_OK) {
                                        displayMessage(window, "Successfully added " + friendUsername + "!", font);
                                    } else {
                                        if (status == StatusInternetCode::BAD_REQUEST) {
                                            displayMessage(window, "Username already added in friends list!", font);
                                        } else {
                                            displayMessage(window, "Username does not exist!", font);
                                        }
                                    }
                                }
                            }

                        } else if (deleteFriendButton.getGlobalBounds().contains(mousePos)) {
                            std::string friendUsername = manageDeleteFriendForm(window, font); // Récupérer le nom d'utilisateur
                            if (!friendUsername.empty()) {
                                sf::Packet friendPacket;
                                friendPacket << "Del Friend" << currentUsername << friendUsername;
                                serverDB.send(friendPacket);
                                friendPacket.clear();

                                if (serverDB.receive(friendPacket) == sf::Socket::Done) {
                                    StatusInternetCode status;
                                    friendPacket >> status;
                                    if (status == StatusInternetCode::SUCCESS_OK) {
                                        displayMessage(window, "Successfully deleted " + friendUsername + "!", font);
                                    } else {
                                        if (status == StatusInternetCode::BAD_REQUEST) {
                                            displayMessage(window, "Username not found in friends list!", font);
                                        } else {
                                            displayMessage(window, "Username does not exist!", font);
                                        }
                                    }
                                }
                            }
                        }
                        else if (listFriendsButton.getGlobalBounds().contains(mousePos)) {
                            handleFriendsList(currentUsername, serverDB, window, font);
                        }
                    }
                    if (inGamesMenu) {
                        if (createGameButton.getGlobalBounds().contains(mousePos)) {
                            inCreateGameMenu = true;

                            if (endlessButton.getGlobalBounds().contains(mousePos)) {
                                std::cout << "Endless mode selected" << std::endl;
                                // TODO: Endless

                            } else if (classicButton.getGlobalBounds().contains(mousePos)) {
                                std::cout << "Classic mode selected" << std::endl;
                                // TODO: Classic

                            } else if (duelButton.getGlobalBounds().contains(mousePos)) {
                                std::cout << "Duel mode selected" << std::endl;
                                // TODO: Duel

                            } else if (royalButton.getGlobalBounds().contains(mousePos)) {
                                std::cout << "Royal mode selected" << std::endl;
                                // TODO: Competition
                            }

                            // TODO: handleCreateGame()

                        } else if (joinGameButton.getGlobalBounds().contains(mousePos)) {
                            std::cout << "Join Game clicked" << std::endl;
                            // TODO: handleJoinGame()
                        }
                    }
                    if (inSendChatMenu) {
                        if (sendChatButton.getGlobalBounds().contains(mousePos)) {
                            std::string message = manageChatForm(window, font); // Récupérer le message à envoyer
                            if (!message.empty()) {
                                sf::Packet sendPacket;
                                sendPacket << "Send Chat" << message << currentUsername;
                                serverDB.send(sendPacket);

                                sf::Packet receivePacket;
                                if (serverDB.receive(receivePacket) == sf::Socket::Done) {
                                    StatusInternetCode status;
                                    receivePacket >> status;
                                    if (status == StatusInternetCode::SUCCESS_OK) {
                                        displayMessage(window, "Message successfully sent!", font);
                                    } else {
                                        displayMessage(window, "An error occurred.", font);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        window.clear(sf::Color::Black);
        window.draw(title);

        if (!inFriendsMenu && !inGamesMenu && !inLeaderboardMenu) {
            window.draw(gamesButton); window.draw(gamesText);
            window.draw(friendsButton); window.draw(friendsText);
            window.draw(sendChatButton); window.draw(sendChatText);
            window.draw(leaderboardButton); window.draw(leaderboardText);
            window.draw(exitButton); window.draw(exitText);

            displayMiniChat(window, font, chatHistory, chatMessage, sendButtonBounds);
            window.display();
        } else {
            if (inFriendsMenu) {
                window.draw(addFriendButton); window.draw(addFriendText);
                window.draw(deleteFriendButton); window.draw(deleteFriendText);
                window.draw(listFriendsButton); window.draw(listFriendsText);
                window.draw(backButton); window.draw(backText);

                displayMiniChat(window, font, chatHistory, chatMessage, sendButtonBounds);
                window.display();
            } else if (inGamesMenu) {
                if (!inCreateGameMenu) {
                    window.draw(createGameButton); window.draw(createGameText);
                    window.draw(joinGameButton); window.draw(joinGameText);
                }
                else if (inCreateGameMenu) {
                    window.draw(endlessButton); window.draw(endlessText);
                    window.draw(classicButton); window.draw(classicText);
                    window.draw(duelButton); window.draw(duelText);
                    window.draw(royalButton); window.draw(royalText);
                }
                window.draw(backButton); window.draw(backText);

                displayMiniChat(window, font, chatHistory, chatMessage, sendButtonBounds);
                window.display();
            } else if (inLeaderboardMenu){
                sf::Packet packet;
                packet << "Get LB";
                serverDB.send(packet);

                sf::Packet responsePacket;

                int attempts = 3;
                while (attempts-- > 0) {
                    if (serverDB.receive(responsePacket) == sf::Socket::Done &&
                        responsePacket.getDataSize() > 0) {
                        break;
                    }
                }

                std::vector<std::pair<std::string, int>> leaderboard;

                sf::Uint32 count;
                responsePacket >> count;

                for (sf::Uint32 i = 0; i < count; ++i) {
                    std::string username;
                    int score;

                    if (!(responsePacket >> username >> score)) {
                        break;
                    }
                    leaderboard.emplace_back(username, score);
                }
                displayLeaderboardGUI(window, font, leaderboard);
            }
        }
    }
}


int main() {
    std::string currentUsername;
    sf::RenderWindow window(sf::VideoMode(1600, 1200), "Menu");

    sf::Font font;
    if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")) {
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
    loginAccountButton.setFillColor(sf::Color(230, 200, 255));
    loginAccountButton.setPosition(625, 250);

    sf::Text loginAccountText("Login Account", font, 30);
    loginAccountText.setFillColor(sf::Color::White);
    loginAccountText.setPosition(675, 260);

    sf::RectangleShape exitButton(sf::Vector2f(350, 60));
    exitButton.setFillColor(sf::Color(255, 105, 97));
    exitButton.setPosition(625, 350);

    sf::Text exitText("Exit", font, 30);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(760, 360);

    sf::Text usernameLabel("Username ", font, 24);
    usernameLabel.setFillColor(sf::Color::White);
    usernameLabel.setPosition(475, 450);

    sf::RectangleShape usernameField(sf::Vector2f(300, 40));
    usernameField.setFillColor(sf::Color(220, 220, 220));
    usernameField.setPosition(625, 445);

    sf::Text usernameText("", font, 20);
    usernameText.setFillColor(sf::Color::Black);
    usernameText.setPosition(625, 460);

    sf::Text passwordLabel("Password ", font, 24);
    passwordLabel.setFillColor(sf::Color::White);
    passwordLabel.setPosition(475, 550);

    sf::RectangleShape passwordField(sf::Vector2f(300, 40));
    passwordField.setFillColor(sf::Color(220, 220, 220));
    passwordField.setPosition(625, 545);

    sf::Text passwordText("", font, 20);
    passwordText.setFillColor(sf::Color::Black);
    passwordText.setPosition(625, 550);

    std::string usernameInput = "";
    std::string passwordInput = "";

    sf::TcpSocket serverDB, serverGameController;

    std::vector<std::pair<std::string, std::string>> chatHistory;
    std::atomic<bool> runningChat(true);

    // Start fetching messages in background
    std::thread chatThread(fetchChatMessages, std::ref(serverDB), std::ref(runningChat), std::ref(chatHistory));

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
                currentUsername = username;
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
                    sendCreateAccountRequest(usernameInput, passwordInput);

                }
                if (isMouseOver(loginAccountButton, mousePos)) {
                    bool loginSuccess = sendLoginRequest(usernameInput, passwordInput);
                    if (loginSuccess) {
                        showMainMenu(window, usernameInput, serverDB, font, chatHistory);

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

            // Remplacer le texte du mot de passe par des '*'
            std::string maskedPassword(passwordInput.length(), '*');
            passwordText.setString(maskedPassword);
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
    runningChat = false;
    if (chatThread.joinable()) {
        chatThread.join();
    }
    return 0;
}