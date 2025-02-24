#include "server.hpp"
#include <SFML/Network.hpp>
#include <iostream>
#include <thread>
#include <vector>

// void updateGridAndBroadcast(sf::TcpSocket* sender, const std::string& grid, int linesBreak, std::vector<sf::TcpSocket*>& clients) {
//     sf::Packet sendPacket;
//     sendPacket << grid << linesBreak;

//     for (auto client : clients) {
//         if (client != sender) {
//             if (client->send(sendPacket) != sf::Socket::Done) {
//                 std::cerr << "Error sending packet to client" << std::endl;
//             }
//         }
//     }
// }


int main() {
    sf::TcpListener listener;
    std::vector<sf::TcpSocket*> clients;
    sf::SocketSelector selector;


    if (listener.listen(5000) != sf::Socket::Done) {
        std::cout << "Error binding to port 5000" << std::endl;
        exit(0);
    }
    std::cout << "Server is listening on port 5000" << std::endl;

    selector.add(listener);
    while (true) {
        if (selector.wait()){
            if (selector.isReady(listener)){
                sf::TcpSocket* client = new sf::TcpSocket;
                if (listener.accept(*client) == sf::Socket::Done) {
                    std::cout << "New client connected" << std::endl;
                    clients.push_back(client);
                    selector.add(*client);
                    // sf::Packet receivePacket;
                    // if (client->receive(receivePacket) == sf::Socket::Done){
                    //     std::string pseudo;
                    //     receivePacket >> pseudo;
                    //     std::cout << pseudo << "is connected" << std::endl; 
                    // }
                } 
                else {
                    std::cout<<"Connection refused. Please Reconnect"<< std::endl;
                }
            } 
            else {
                for(size_t i=0 ; i < clients.size(); i++){
                    if (selector.isReady(*clients[i])) {
                        sf::Packet receivedPacket;
                        std::cout<<"into the server" << std::endl;
                        if (clients[i]->receive(receivedPacket) == sf::Socket::Done){
                            std::string grid;
                            int linesBreak;
                            receivedPacket >> grid >> linesBreak;
                            std::cout << std::to_string(grid.size())<< std::endl;
                            std::cout <<"message en clair dans le serveur:" + (grid)<< std::endl;
                            std::cout<<"received grid and linesBreak"<< std::endl; 
                            for(size_t j = 0; j < clients.size(); j++){
                                if (i != j){
                                    clients[j] -> send(receivedPacket);
                                }
                            }
                        }

                        // if (client.receive(data, sizeof(data), received) == sf::Socket::Done) {
                        //     std::cout << "Received: " << data << std::endl;
                        //     client.send(data, received); // Echo back the received data
                        // } else {
                        //     selector.remove(client);
                        //     delete *it;
                        //     clients.erase(it);
                        //     break;
                        // }
                    }
                }
            }
        }
    }

    for (auto client : clients) {
        delete client;
    }

    return 0;
}