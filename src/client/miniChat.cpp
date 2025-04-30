#include "../include/miniChat.hpp"

MiniChat::MiniChat(sf::TcpSocket& serverDBRef, std::string& currentUsernameRef)
    : serverDB(serverDBRef),
      currentUsername(currentUsernameRef),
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
      scrollUpButton(TextButtonConfig{
          .baseConfig = {
              .position = sf::Vector2f(330, 60),
              .size = sf::Vector2f(40, 30),
              .color = sf::Color(128, 204, 98)
          },
          .string = "Up",
          .stringColor = sf::Color::White
      }),
      scrollDownButton(TextButtonConfig{
          .baseConfig = {
              .position = sf::Vector2f(330, 430),
              .size = sf::Vector2f(50, 30),
              .color = sf::Color(128, 204, 98)
          },
          .string = "Down",
          .stringColor = sf::Color::White
      }),
      running(true)
{
    //chatScrollOffset = std::max(0, (int)chatHistory.size() - chatMaxLines);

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
    scrollUpButton.setFontSize(fontSize);
    scrollDownButton.setFontSize(fontSize);

    // Send button callback
    sendButton.setCallback([this]() {
    std::string message = inputBox.getString();
    if (!message.empty()) {
        ChatManager::sendMessage(serverDB, message, this->currentUsername);
        inputBox.clear();
    }
    });

    // Scroll button callbacks
    scrollUpButton.setCallback([this]() {
        if (chatScrollOffset > 0) {
            chatScrollOffset--;
        }
    });

    scrollDownButton.setCallback([this]() {
        if (chatScrollOffset < (int)chatHistory.size() - chatMaxLines) {
            chatScrollOffset++;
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
    scrollUpButton.handleEvent(event);
    scrollDownButton.handleEvent(event);
}

void MiniChat::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(background, states);
    target.draw(title, states);

    if (chatHistory.size() > chatMaxLines && chatScrollOffset == 0) {
        const_cast<int&>(chatScrollOffset) = (int)chatHistory.size() - chatMaxLines;
    }

    int y = 60;
    int startIndex = chatScrollOffset;
    int endIndex = std::min(startIndex + chatMaxLines, (int)chatHistory.size());

    for (int i = startIndex; i < endIndex; ++i) {
        chatLine.setString(chatHistory[i].first + ": " + chatHistory[i].second);
        chatLine.setPosition(30, y);
        target.draw(chatLine, states);
        y += 20;
    }

    target.draw(inputBox, states);
    target.draw(sendButton, states);
    target.draw(scrollUpButton, states);
    target.draw(scrollDownButton, states);
}


