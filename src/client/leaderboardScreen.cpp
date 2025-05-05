#include "../include/leaderboardScreen.hpp"


LeaderboardScreen::LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window, sf::TcpSocket& serverDB)
: screenManager(screenManager),
  serverDB(serverDB),
  window(window)
{}

LeaderboardScreen::~LeaderboardScreen(){}

void LeaderboardScreen::handleEvent(const sf::Event& event) {}

void LeaderboardScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {}

void LeaderboardScreen::onEnter() {
    std::vector<std::pair<std::string, int>> leaderboard = fetchLeaderboard(serverDB);
    displayLeaderboard(window, ResourceManager::getInstance().getFont("default"), leaderboard);
}

std::vector<std::pair<std::string, int>> LeaderboardScreen::fetchLeaderboard(sf::TcpSocket& serverDB) {
    std::vector<std::pair<std::string, int>> leaderboard;
    sf::Packet packet;
    packet << "Get LB";
    serverDB.send(packet);
    sf::Packet responsePacket;

    int attempts = 5;
    bool receivedData = false;

    while (attempts-- > 0) {
        if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
            std::string responseType;
            responsePacket >> responseType;

            if (responseType == "LB") {
                sf::Uint32 count;
                responsePacket >> count;

                for (sf::Uint32 i = 0; i < count; ++i) {
                    std::string username;
                    int score;

                    if (!(responsePacket >> username >> score)) {
                        break;
                    }
                    leaderboard.emplace_back(username, score);
                }
                receivedData = true;
                break;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    return leaderboard;
}

void LeaderboardScreen::displayLeaderboard(sf::RenderWindow& window, const sf::Font& font, const std::vector<std::pair<std::string, int>>& leaderboard) {
    window.clear(sf::Color::Black);


    sf::Text title("== Leaderboard ==", font, 40);
    title.setFillColor(sf::Color(173, 216, 230));
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 30);
    window.draw(title);

    float yOffset = 100.f;
    int rank = 1;

    for (const auto& entry : leaderboard) {
        std::ostringstream ss;
        ss << rank << ". " << entry.first << " - " << entry.second;

        sf::Text line(ss.str(), font, 24);
        line.setFillColor(sf::Color::White);
        line.setPosition(window.getSize().x / 2.f - line.getLocalBounds().width / 2.f, yOffset);
        window.draw(line);

        yOffset += 35.f;
        ++rank;

        if (yOffset > window.getSize().y - 50)
            break;
    }

    sf::Text exitText("Press any key to leave...", font, 24);
    exitText.setFillColor(sf::Color(200, 200, 200));
    exitText.setPosition(window.getSize().x / 2.f - exitText.getLocalBounds().width / 2.f, yOffset + 40);
    window.draw(exitText);

    window.display();


    bool waiting = true;
    while (waiting) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::KeyPressed || event.type == sf::Event::MouseButtonPressed) {
                isChatBlocked.store(false);
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
                return;
            }
        }
    }
}

