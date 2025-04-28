#include "../include/miniChat.hpp"

MiniChat::MiniChat(sf::TcpSocket& serverDBRef, std::string currentUsername)
    : serverDB(serverDBRef),
      currentUsername(currentUsername),
      isFocused(false),
      inputBox(InputBoxConfig{
          .position = sf::Vector2f(30, 470),
          .size = sf::Vector2f(280, 30),
          .color = sf::Color::White,
          .placeholder = "Type a message...",
          .stringColor = sf::Color::Black
      }),
      sendButton(TextButtonConfig{
          .baseConfig = {
              .position = sf::Vector2f(320, 470),
              .size = sf::Vector2f(80, 30),
              .color = sf::Color(128, 204, 98)
          },
          .string = "Send",
          .stringColor = sf::Color::White
      }),
      running(true),
      chatScrollOffset(0)
{
    const sf::Font& font = ResourceManager::getInstance().getFont("font");

    const int fontSize = 16;

    // Background
    background.setPosition(20, 20);
    background.setSize(sf::Vector2f(400, 500));
    background.setFillColor(sf::Color(50, 50, 50, 200));

    // Title
    title.setFont(font);
    title.setCharacterSize(24);
    title.setString("Chat");
    title.setFillColor(sf::Color::White);
    title.setPosition(30, 25);

    // Chats
    chatLine.setFont(font);
    chatLine.setCharacterSize(fontSize);
    chatLine.setFillColor(sf::Color::White);

    // Set font size for input box and send button
    inputBox.setFontSize(fontSize);
    sendButton.setFontSize(fontSize);

    // Send button callback
    sendButton.setCallback([this, currentUsername]() {
    std::string message = inputBox.getString();
    if (!message.empty()) {
        ChatManager::sendMessage(serverDB, message, this->currentUsername);
        inputBox.clear();
    }
    });

    // Fetching msgs thread
    fetchThread = std::thread(ChatManager::fetchMessages, std::ref(serverDB), std::ref(running), std::ref(chatHistory));
}


MiniChat::~MiniChat() {
    running = false;
    if (fetchThread.joinable()) {
        fetchThread.join();
    }
}

void MiniChat::handleEvent(const sf::Event& event) {
    sendButton.handleEvent(event);
    inputBox.handleEvent(event);

    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
        if (inputBox.hovering(mousePos)) {
            inputBox.setIsFocused(true);
        } else {
            inputBox.setIsFocused(false);
        }
    }

    if (event.type == sf::Event::TextEntered) {
        if (inputBox.getFocused()) {
            if (event.text.unicode == '\b') {
                inputBox.removeLastChar();
            } else if (event.text.unicode == '\r' || event.text.unicode == '\n') {
                if (!inputBox.getString().empty()) {
                    ChatManager::sendMessage(serverDB, inputBox.getString(), this->currentUsername);
                    inputBox.clear();
                }
            } else if (event.text.unicode < 128) {
                inputBox.addChar(static_cast<char>(event.text.unicode));
            }
        }
    }
}

void MiniChat::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(background, states);
    target.draw(title, states);

    int y = 60;
    for (size_t i = std::max(0, (int)chatHistory.size() - 20); i < chatHistory.size(); ++i) {
        chatLine.setString(chatHistory[i].first + ": " + chatHistory[i].second);
        chatLine.setPosition(30, y);
        target.draw(chatLine, states);
        y += 20;
    }

    target.draw(inputBox, states);
    target.draw(sendButton, states);
}