// bool connectToServer(const std::string& ip, unsigned short port) {
//     if (gameServer.connect(ip, port) != sf::Socket::Done) {
//         std::cerr << "Failed to connect to game server." << std::endl;
//         return false;
//     }
//     return true;
// }

// void matchmaking() {
//     sf::Font font;
//     if (!font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf")) {
//         std::cerr << "Failed to load font." << std::endl;
//         return;
//     }

//     sf::Text title("Matchmaking", font, 50);
//     title.setFillColor(sf::Color::White);
//     title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);

//     sf::Text waitingText("Waiting for players...", font, 30);
//     waitingText.setFillColor(sf::Color::White);
//     waitingText.setPosition(window.getSize().x / 2.f - waitingText.getLocalBounds().width / 2.f, 200);

//     sf::Packet packet;
//     packet << "Be Player";
//     gameServer.send(packet);

//     std::vector<std::string> players;
//     while (window.isOpen()) {
//         sf::Event event;
//         while (window.pollEvent(event)) {
//             if (event.type == sf::Event::Closed) {
//                 window.close();
//                 return;
//             }
//         }

//         packet.clear();
//         packet << "Get Matchmaking";
//         gameServer.send(packet);

//         if (gameServer.receive(packet) == sf::Socket::Done) {
//             StatusInternetCode status;
//             packet >> status;
//             if (status == StatusInternetCode::LAUNCH) {
//                 break;
//             }
//             packet >> players;

//             window.clear(sf::Color::Black);
//             window.draw(title);
//             window.draw(waitingText);

//             float yOffset = 300;
//             for (const auto& player : players) {
//                 sf::Text playerText(player, font, 24);
//                 playerText.setFillColor(sf::Color::White);
//                 playerText.setPosition(100, yOffset);
//                 yOffset += 40;
//                 window.draw(playerText);
//             }

//             window.display();
//         }
//     }

//     packet >> idPlayer;
//     nbPlayer = players.size();
// }
