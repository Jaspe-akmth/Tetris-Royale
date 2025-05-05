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


    sf::Text title("== Leaderboard ==", font, 60);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);
    window.draw(title);

    float yOffset = 150.f;
    float lineHeight = 50.f;
    float padding = 20.f;
    float frameWidth = 700.f;
    float frameHeight = std::min(lineHeight * leaderboard.size() + 2 * padding, window.getSize().y - 300.f);
    float frameX = window.getSize().x / 2.f - frameWidth / 2.f;
    float frameY = yOffset - padding;


    sf::RectangleShape frame(sf::Vector2f(frameWidth, frameHeight));
    frame.setPosition(frameX, frameY);
    frame.setFillColor(sf::Color(50, 50, 50, 150));
    frame.setOutlineColor(sf::Color::Cyan);
    frame.setOutlineThickness(4.f);
    window.draw(frame);

    std::vector<sf::Text> lines;
    std::vector<sf::FloatRect> bounds;

    int rank = 1;
    float lineY = yOffset;

    for (const auto& entry : leaderboard) {
        std::ostringstream ss;
        ss << rank << ". " << entry.first << " - " << entry.second;

        sf::Text line(ss.str(), font, 36);
        line.setPosition(window.getSize().x / 2.f - line.getLocalBounds().width / 2.f, lineY);


        if (rank == 1) line.setFillColor(sf::Color(255, 215, 0));
        else if (rank == 2) line.setFillColor(sf::Color(192, 192, 192));
        else if (rank == 3) line.setFillColor(sf::Color(205, 127, 50));
        else line.setFillColor(sf::Color::White);

        lines.push_back(line);
        bounds.push_back(line.getGlobalBounds());

        lineY += lineHeight;
        ++rank;

        if (lineY > frameY + frameHeight - 30)
            break;
    }

    sf::Text exitText("Press any key to leave...", font, 28);
    exitText.setFillColor(sf::Color(200, 200, 200));
    exitText.setPosition(window.getSize().x / 2.f - exitText.getLocalBounds().width / 2.f, frameY + frameHeight + 30.f);


    window.display();
    bool waiting = true;

    while (waiting) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (event.type == sf::Event::KeyPressed || event.type == sf::Event::MouseButtonPressed) {
                isChatBlocked.store(false);
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
                return;
            }
        }


        window.clear(sf::Color::Black);
        window.draw(title);
        window.draw(frame);

        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        for (size_t i = 0; i < lines.size(); ++i) {
            if (bounds[i].contains(static_cast<sf::Vector2f>(mousePos))) {
                sf::RectangleShape highlight(sf::Vector2f(bounds[i].width + 20.f, bounds[i].height + 10.f));
                highlight.setFillColor(sf::Color(100, 100, 255, 100));
                highlight.setPosition(bounds[i].left - 10.f, bounds[i].top - 5.f);
                window.draw(highlight);
            }
            window.draw(lines[i]);
        }

        window.draw(exitText);
        window.display();
    }
}


