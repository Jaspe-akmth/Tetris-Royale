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
      scrollUpButton(IconButtonConfig{
          .baseConfig = {
              .position = sf::Vector2f(370, 60),
              .size = sf::Vector2f(30, 30),
              .color = sf::Color(69, 69, 69)
          },
          .iconPath = "res/icons/up_arrow.png",
          .iconScale = {0.025f, 0.025f}
      }),
      scrollDownButton(IconButtonConfig{
          .baseConfig = {
              .position = sf::Vector2f(370, 430),
              .size = sf::Vector2f(30, 30),
              .color = sf::Color(69, 69, 69)
          },
          .iconPath = "res/icons/down_arrow.png",
          .iconScale = {0.025f, 0.025f}
      }),
      running(true)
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
        if (chatScrollOffset < (int)allWrappedLines.size() - maxVisibleLines) {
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

std::vector<std::string> MiniChat::wrapText(const std::string& text, unsigned maxWidth, const sf::Font& font, unsigned fontSize) const {
    std::vector<std::string> lines;
    std::string currentLine, word;
    std::istringstream stream(text);

    while (stream >> word) {
        std::string testLine = currentLine.empty() ? word : currentLine + " " + word;
        sf::Text testText(testLine, font, fontSize);

        if (testText.getLocalBounds().width > maxWidth) {
            if (!currentLine.empty()) {
                lines.push_back(currentLine);
                currentLine = word;
            } else {
                lines.push_back(word);
                currentLine.clear();
            }
        } else {
            currentLine = testLine;
        }
    }

    if (!currentLine.empty()) {
        lines.push_back(currentLine);
    }

    return lines;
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

    if(allWrappedLines.empty()) {
      for (const auto& msg : chatHistory) {
        std::string fullMessage = msg.first + ": " + msg.second;
        auto wrapped = wrapText(fullMessage, 340, *chatLine.getFont(), chatLine.getCharacterSize());
        const_cast<std::vector<std::string>&>(allWrappedLines).insert(allWrappedLines.end(), wrapped.begin(), wrapped.end());
      }
      const_cast<std::vector<std::pair<std::string, std::string>>&>(cachedChatHistory) = chatHistory;
    }

    if(chatHistory.size() > cachedChatHistory.size()) {
      auto newMessagesBegin = chatHistory.begin() + cachedChatHistory.size();
      int newLinesAdded = 0;

      for (auto it = newMessagesBegin; it != chatHistory.end(); ++it) {
        std::string fullMessage = it->first + ": " + it->second;
        auto wrapped = wrapText(fullMessage, 340, *chatLine.getFont(), chatLine.getCharacterSize());
        newLinesAdded += wrapped.size();
        const_cast<std::vector<std::string>&>(allWrappedLines).insert(allWrappedLines.end(), wrapped.begin(), wrapped.end());
      }

      const_cast<int&>(chatScrollOffset) += newLinesAdded;
      const_cast<std::vector<std::pair<std::string, std::string>>&>(cachedChatHistory) = chatHistory;
    }

    if (!firstDrawDone && !allWrappedLines.empty()) {
        int totalLines = (int)allWrappedLines.size();
        const_cast<int&>(chatScrollOffset) = std::max(0, totalLines - maxVisibleLines);
        const_cast<bool&>(firstDrawDone) = true;
    }

    // If no messages, show loading text
    if (chatHistory.empty()) {
        sf::Text loadingText;
        loadingText.setFont(ResourceManager::getInstance().getFont("font"));
        loadingText.setCharacterSize(16);
        loadingText.setFillColor(sf::Color::White);
        loadingText.setString("Loading...");
        loadingText.setPosition(170, 250);
        target.draw(loadingText, states);
    } else {
        int y = 60;
        int endLine = std::min(chatScrollOffset + maxVisibleLines, (int)allWrappedLines.size());
        for (int i = chatScrollOffset; i < endLine; ++i) {
            std::string line = allWrappedLines[i];
            std::size_t colonPos = line.find(':');

            if (colonPos != std::string::npos) {
                // Texte pour l'username
                sf::Text nameText;
                nameText.setFont(*chatLine.getFont());
                nameText.setCharacterSize(chatLine.getCharacterSize());
                nameText.setFillColor(getColorForUsername(line.substr(0, colonPos)));
                nameText.setString(line.substr(0, colonPos + 1)); // inclut ':'
                nameText.setPosition(30, y);

                // Texte pour le message
                sf::Text msgText;
                msgText.setFont(*chatLine.getFont());
                msgText.setCharacterSize(chatLine.getCharacterSize());
                msgText.setFillColor(sf::Color::White); // message standard
                msgText.setString(line.substr(colonPos + 1));
                msgText.setPosition(nameText.getGlobalBounds().left + nameText.getGlobalBounds().width + 5.f, y);

                target.draw(nameText, states);
                target.draw(msgText, states);
            } else {
                // ligne sans username (fallback)
                chatLine.setString(line);
                chatLine.setPosition(30, y);
                target.draw(chatLine, states);
            }

            y += 20;
        }
    }

    target.draw(inputBox, states);
    target.draw(sendButton, states);
    target.draw(scrollUpButton, states);
    target.draw(scrollDownButton, states);
}

const std::vector<sf::Color> predefinedColors = {
        sf::Color(255, 105, 97),   // rouge clair
        sf::Color(135, 206, 250),  // bleu clair
        sf::Color(144, 238, 144),  // vert clair
        sf::Color(221, 160, 221),  // violet pâle
        sf::Color(255, 182, 193),  // rose clair
        sf::Color(255, 165, 0),    // orange
        sf::Color(175, 238, 238),  // turquoise clair
        sf::Color(255, 228, 181),  // beige clair
        sf::Color(240, 128, 128)   // saumon
};



sf::Color MiniChat::getColorForUsername(const std::string& username) const {
    if (username == currentUsername) {
        return sf::Color::Green; // Couleur spéciale pour soi-même
    }

    auto it = usernameColorMap.find(username);
    if (it != usernameColorMap.end()) {
        return it->second;
    }

    std::hash<std::string> hasher;
    size_t index = hasher(username) % predefinedColors.size();

    return usernameColorMap[username] = predefinedColors[index];
}


