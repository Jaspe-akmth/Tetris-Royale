#include "../include/chatManager.hpp"

// Continuously fetch chat messages from the server
void ChatManager::fetchMessages(sf::TcpSocket& serverDB, std::atomic<bool>& running, std::vector<std::pair<std::string, std::string>>& chatHistory){
    while (running) // Run while the flag indicates the app is active
    {
        if (isChatBlocked.load()) {
            // If chat is currently blocked, wait briefly
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        } else {
            // Prepare and send a request to fetch the latest chat messages
            sf::Packet getPacket;
            getPacket << "Get Chat";
            serverDB.send(getPacket);

            std::string responseType;
            sf::Packet responsePacket;
            // Wait for the server's response
            if (serverDB.receive(responsePacket) == sf::Socket::Done)
            {
                responsePacket >> responseType;
                // Ensure the response is indeed a chat update
                if (responseType == "CHAT")
                {
                    sf::Uint32 messageCount;
                    responsePacket >> messageCount;

                    // Temporarily store the new chat history
                    std::vector<std::pair<std::string, std::string>> newHistory;
                    for (sf::Uint32 i = 0; i < messageCount; ++i)
                    {
                        std::string username, message;
                        responsePacket >> username >> message;
                        newHistory.emplace_back(username, message);
                    }

                    // Update chat history only if new messages were received
                    if (newHistory != chatHistory)
                    {
                        chatHistory = newHistory;
                    }
                }
            }

            // Wait before polling for new messages again (1 second)
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
    }
}

// Send a message to the server to be added to the chat
void ChatManager::sendMessage(sf::TcpSocket& serverDB, std::string message, std::string username)
{
    sf::Packet sendPacket;
    // Package the message with the "Send Chat" command
    sendPacket << "Send Chat" << message << username;
    serverDB.send(sendPacket);
}
