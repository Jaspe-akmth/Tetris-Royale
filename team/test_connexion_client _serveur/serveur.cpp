#include <SFML/Network.hpp>
#include <iostream>

int main(){
    char data [100] = "I don't know?";
    sf::TcpListener listener;
    // lie l'écouteur à un port
    std::cout<<sf::IpAddress::getPublicAddress()<<std::endl;
    if (listener.listen(5000) != sf::Socket::Done){
        std::cout<< "?" << std::endl;
    }
    std::cout<< "j'ai réussi à écouter!" << std::endl;
    // accepte une nouvelle connexion
    sf::TcpSocket client;
    if (listener.accept(client) != sf::Socket::Done){
        std::cout<< "n'accepte pas le client" << std::endl;
    }
    else{
        std::cout<< "est connecté au client" << std::endl;
    }
}