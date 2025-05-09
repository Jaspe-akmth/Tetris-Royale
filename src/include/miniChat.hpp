<<<<<<< HEAD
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
#include <unordered_map>

/**
 * @class MiniChat
 * @brief Represents a mini chat interface for the application.
 * 
 * This class provides functionality for sending and receiving chat messages, 
 * displaying chat history, and handling user interactions with the chat interface.
 */
class MiniChat : public sf::Drawable {
public:
    /**
     * @brief Constructs a MiniChat object.
     * 
     * @param serverDB Reference to the database server socket.
     * @param currentUsername Reference to the username of the current user.
     */
    MiniChat(sf::TcpSocket& serverDB, std::string& currentUsername);

    /**
     * @brief Destructor for the MiniChat class.
     */
    ~MiniChat();

    /**
     * @brief Handles user input events for the chat interface.
     * 
     * @param event The SFML event to handle.
     */
    void handleEvent(const sf::Event& event);

    /**
     * @brief Updates the chat interface, including fetching new messages.
     */
    void update();

private:
    /**
     * @brief Draws the chat interface on the specified render target.
     * 
     * @param target The render target to draw on.
     * @param states The render states to apply during drawing.
     */
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    /**
     * @brief Wraps text to fit within a specified width.
     * 
     * @param text The text to wrap.
     * @param maxWidth The maximum width for the text.
     * @param font The font used for the text.
     * @param fontSize The font size used for the text.
     * @return A vector of strings representing the wrapped lines.
     */
    std::vector<std::string> wrapText(const std::string& text, unsigned maxWidth, const sf::Font& font, unsigned fontSize) const;

    sf::TcpSocket& serverDB; /**< Reference to the database server socket. */
    std::string& currentUsername; /**< Reference to the username of the current user. */

    sf::Font font; /**< The font used for rendering text. */
    sf::Text title; /**< The title of the chat interface. */
    sf::RectangleShape background; /**< The background of the chat interface. */
    bool isFocused; /**< Indicates whether the chat interface is currently focused. */
    InputBox inputBox; /**< The input box for entering chat messages. */
    TextButton sendButton; /**< The button for sending chat messages. */

    IconButton scrollUpButton; /**< The button for scrolling up in the chat history. */
    IconButton scrollDownButton; /**< The button for scrolling down in the chat history. */

    std::vector<std::pair<std::string, std::string>> chatHistory; /**< The chat history containing messages and usernames. */
    std::vector<std::pair<std::string, std::string>> cachedChatHistory; /**< Cached chat history for efficient rendering. */
    mutable sf::Text chatLine; /**< A text object for rendering individual chat lines. */
    int chatScrollOffset = 0; /**< The current scroll offset for the chat history. */
    std::vector<std::string> allWrappedLines; /**< All wrapped lines of chat messages. */
    int maxVisibleLines = 20; /**< The maximum number of visible chat lines. */

    std::atomic<bool> running; /**< Indicates whether the chat fetch thread is running. */
    std::thread fetchThread; /**< Thread for fetching chat messages from the server. */

    bool firstDrawDone = false; /**< Indicates whether the chat interface has been drawn for the first time. */

    /**
     * @brief Updates the chat history by fetching new messages.
     */
    void updateChatHistory();

    /**
     * @brief Fetches messages from the server in a separate thread.
     */
    void fetchMessagesThread();

    mutable std::unordered_map<std::string, sf::Color> usernameColorMap; /**< A map of usernames to their associated colors. */

    /**
     * @brief Gets a color associated with a username.
     * 
     * @param username The username to get the color for.
     * @return The color associated with the username.
     */
    sf::Color getColorForUsername(const std::string& username) const;
};
=======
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
>>>>>>> main
