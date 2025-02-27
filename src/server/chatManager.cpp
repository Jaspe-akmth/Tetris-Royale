#include "../include/chatManager.hpp"

ChatManager::ChatManager(DatabaseManager& db, sf::TcpSocket& clientSocket, const std::string& username)
    : db(db), clientSocket(clientSocket), username(username) {
    chatWin = newwin(20, 50, 5, 5);
    inputWin = newwin(3, 50, 25, 5);
}

void ChatManager::startChat() {
    box(chatWin, 0, 0);
    mvwprintw(chatWin, 1, 2, "Chat");
    wrefresh(chatWin);

    box(inputWin, 0, 0);
    wrefresh(inputWin);

    std::vector<std::pair<std::string, std::string>> messages = db.getMessages();

    while (true) {
        displayMessages(messages);

        std::string msgStr = getUserInput();
        if (msgStr == "/exit") break; // Task: replace this with a button to leave the chat instead of using a command

        if (!msgStr.empty()) {
            db.sendMessage(username, msgStr);
            sf::Packet packet;
            packet << username << msgStr;
            clientSocket.send(packet);

            messages = db.getMessages();
        }
    }

    delwin(chatWin);
    delwin(inputWin);
}

void ChatManager::displayMessages(const std::vector<std::pair<std::string, std::string>>& messages) {
    werase(chatWin);
    box(chatWin, 0, 0);
    mvwprintw(chatWin, 1, 2, "Public Chat");

    int line = 2;
    for (const auto& msg : messages) {
        mvwprintw(chatWin, line++, 2, "%s: %s", msg.first.c_str(), msg.second.c_str());
    }
    wrefresh(chatWin);
}

std::string ChatManager::getUserInput() {
    werase(inputWin);
    box(inputWin, 0, 0);
    mvwprintw(inputWin, 1, 2, "Type: ");
    wrefresh(inputWin);

    char message[256];
    echo();
    mvwgetnstr(inputWin, 1, 8, message, 255);
    noecho();

    return std::string(message);
}
