#include <string>
#include<SFML/Network.hpp>
#include <iostream>
#include <vector>

#include "../include/controller.hpp"


int main() {
    sf::TcpListener listener;
    std::vector<sf::TcpSocket*> clients;
    sf::SocketSelector selector;
	Controller controller;
    std::vector<int> idMatchmaking; 
    std::vector<Grid> gridsOfGames;
    //std::vector<std::string> usernames;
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
                            std::string request;
                            receivedPacket >> request;
                            std::vector<std::string> data;
							int status = controller.choiceServices(request, receivedPacket, data, i, idMatchmaking, gridsOfGames);  //TODO
                            receivedPacket.clear();
                            receivedPacket << status; 
                            if (!data.empty()){
                                receivedPacket << "data is not empty"; 
                            }
                            if (!gridsOfGames.empty()){
                                receivedPacket << "gridsOfGames is not empty";
                            }
                            //For the matchmaking screen 
                            for (size_t j = 0; j < data.size(); j++){
                                receivedPacket << data[j];
                            }
                            //For the distribution of grids
                            for (size_t j = 0; j < gridsOfGames.size(); j++){
                                receivedPacket << gridsOfGames[j];
                            }
                            //the case of the game is running
                            if(!idMatchmaking.size() != 1){
                                for (size_t j = 0; j < idMatchmaking.size(); j++){
                                    clients[idMatchmaking[j]]-> send(receivedPacket);
                                }
                            }
                            else{
                                clients[i]->send(receivedPacket);
                            }
                        }
                        else if(clients[i] -> receive(receivedPacket) == sf::Socket::Disconnected){
                            selector.remove(*clients[i]);
                            delete clients[i];
                            clients.erase(clients.begin() + i);
                            std::cout<<"Client disconnected" << std::endl;
                        }
                    }
                }
            }
        }
    }

    // for (auto client : clients) {
    //     delete client;
    // }

    return 0;
}
