#include <SFML/Network.hpp>
#include <iostream>

int main(){
    char data [100] = "I don't know?";
    sf::TcpListener listener;
    // lie l'écouteur à un port
    std::cout<<sf::IpAddress::getPublicAddress()<<std::endl;
    if (listener.listen(6000) != sf::Socket::Done){
        std::cout<< "N'arrive pas à écouter le port 6000 " << std::endl;
    }
    sf::SocketSelector selector;
    selector.add(listener);
    std::cout<< "j'ai réussi à écouter!" << std::endl;
    // accepte une nouvelle connexion
    std::vector<sf::TcpSocket*> clients;
    while (true) {
        if (selector.wait()) { // Attendre une activité sur un socket
            if (selector.isReady(listener)) {
                // Un nouveau client essaie de se connecter
                sf::TcpSocket* newClient = new sf::TcpSocket();
                if (listener.accept(*newClient) == sf::Socket::Done) {
                    std::cout << "Nouveau client connecté !\n";
                    clients.push_back(newClient);
                    selector.add(*newClient); // Ajouter le client au sélecteur
                } else {
                    delete newClient;
                }
            } else {
                // Vérifier chaque client
                for (auto it = clients.begin(); it != clients.end(); ) {
                    sf::TcpSocket* client = *it;
                    if (selector.isReady(*client)) {
                        char buffer[1024];
                        std::size_t received;
                        if (client->receive(buffer, sizeof(buffer), received) == sf::Socket::Done) {
                            std::string message(buffer, received);
                            std::cout << "Message reçu : " << message << "\n";
                        } else {
                            // Déconnexion du client
                            std::cout << "Client déconnecté.\n";
                            selector.remove(*client);
                            delete client;
                            it = clients.erase(it); // Supprimer de la liste
                            continue;
                        }
                    }
                    ++it;
                }
            }
        }
    }
}