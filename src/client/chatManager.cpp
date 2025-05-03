#include "../include/chatManager.hpp"
#include "../include/globalState.hpp"

#include <iostream>

void ChatManager::fetchMessages(sf::TcpSocket& serverDB, std::atomic<bool>& running, std::vector<std::pair<std::string, std::string>>& chatHistory){
    while (running)
    {
        if (isChatBlocked.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        } else
        {
            sf::Packet getPacket;
            getPacket << "Get Chat";
            serverDB.send(getPacket);

            std::string responseType;
            sf::Packet responsePacket;
            if (serverDB.receive(responsePacket) == sf::Socket::Done)
            {
                responsePacket >> responseType;
                if (responseType == "CHAT")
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
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(1000));  // Fetch messages every second
        }
        }
}

void ChatManager::sendMessage(sf::TcpSocket& serverDB, std::string message, std::string username)
{
    sf::Packet sendPacket;
    sendPacket << "Send Chat" << message << username;
    serverDB.send(sendPacket);
}