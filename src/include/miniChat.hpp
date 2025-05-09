#pragma once

#include "textButton.hpp"
#include "iconButton.hpp"
#include "inputBox.hpp"
#include "chatManager.hpp"
#include "resourceManager.hpp"

#include <SFML/Network.hpp>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <sstream>
#include <iostream>

class MiniChat : public sf::Drawable {
public:
    MiniChat(sf::TcpSocket& serverDB, std::string& currentUsername);
    ~MiniChat();

    void handleEvent(const sf::Event& event);
    void update();

private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    std::vector<std::string> wrapText(const std::string& text, unsigned maxWidth, const sf::Font& font, unsigned fontSize) const;
    sf::TcpSocket& serverDB;
    std::string& currentUsername;

    sf::Font font;
    sf::Text title;
    sf::RectangleShape background;
    bool isFocused;
    InputBox inputBox;
    TextButton sendButton;


    IconButton scrollUpButton;
    IconButton scrollDownButton;

    std::vector<std::pair<std::string, std::string>> chatHistory;
    std::vector<std::pair<std::string, std::string>> cachedChatHistory;
    mutable sf::Text chatLine;
    int chatScrollOffset = 0;
    std::vector<std::string> allWrappedLines;
    int maxVisibleLines = 20;

    std::atomic<bool> running;
    std::thread fetchThread;

    bool firstDrawDone = false;

    void updateChatHistory();
    void fetchMessagesThread();
    mutable std::unordered_map<std::string, sf::Color> usernameColorMap;


    sf::Color getColorForUsername(const std::string& username) const;

};
