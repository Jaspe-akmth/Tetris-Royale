// #pragma once
// #include <SFML/Network.hpp>
// #include <iostream>
// #include <thread>
// #include <vector>

// int main() {
//     sf::TcpListener listener;
//     std::vector<sf::TcpSocket*> clients;
//     sf::SocketSelector selector;


//     if (listener.listen(5000) != sf::Socket::Done) {
//         std::cout << "Error binding to port 5000" << std::endl;
//         return -1;
//     }
//     std::cout << "Server is listening on port 5000" << std::endl;

//     selector.add(listener);
//     while (true) {
//         if (selector.wait()) {
//             if (selector.isReady(listener)) {
//                 sf::TcpSocket* client = new sf::TcpSocket;
//                 if (listener.accept(*client) == sf::Socket::Done) {
//                     std::cout << "New client connected" << std::endl;
//                     clients.push_back(client);
//                     selector.add(*client);
//                 } else {
//                     delete client;
//                 }
//             } else {
//                 for (auto it = clients.begin(); it != clients.end(); ++it) {
//                     sf::TcpSocket& client = **it;
//                     if (selector.isReady(client)) {
//                         char data[82];
//                         std::size_t received;
//                         if (client.receive(data, sizeof(data), received) == sf::Socket::Done) {
//                             std::cout << "Received: " << data << std::endl;
//                             client.send(data, received); // Echo back the received data
//                         } else {
//                             selector.remove(client);
//                             delete *it;
//                             clients.erase(it);
//                             break;
//                         }
//                     }
//                 }
//             }
//         }
//     }

//     for (auto client : clients) {
//         delete client;
//     }

//     return 0;
// }