#include "../include/leaderboardScreen.hpp"


LeaderboardScreen::LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window, sf::TcpSocket& serverDB): 
    screenManager(screenManager),
    serverDB(serverDB),
    window(window),
    highlighted(-1)
{}

LeaderboardScreen::~LeaderboardScreen(){}

void LeaderboardScreen::handleEvent(const sf::Event& event) {
    switch(event.type){
        case sf::Event::MouseButtonPressed:
            screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
            break;
        case sf::Event::MouseButtonReleased:

            leaderboard = fetchLeaderboard(serverDB);
            break;
        case sf::Event::MouseMoved:
            {
                sf::Vector2f mousePos = {static_cast<float>(event.mouseMove.x), static_cast<float>(event.mouseMove.y)};
                for(size_t i = 0; i < lines.size(); ++i){
                    if (bounds[i].contains(mousePos)){
                        highlighted = static_cast<int>(i);
                    }
                }
            }

        default:
            break;
    }
}

void LeaderboardScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    displayLeaderboard(target, states, leaderboard);
}

std::vector<std::pair<std::string, int>> LeaderboardScreen::fetchLeaderboard(sf::TcpSocket& serverDB) {
    std::vector<std::pair<std::string, int>> leaderboard;
    sf::Packet packet;
    packet << "Get LB";
    serverDB.send(packet);
    sf::Packet responsePacket;

    int attempts = 5;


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

                break;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    return leaderboard;
}

void LeaderboardScreen::displayLeaderboard(sf::RenderTarget& target, sf::RenderStates states, const std::vector<std::pair<std::string, int>>& leaderboard) const {
    target.clear(sf::Color::Black);
    auto font = ResourceManager::getInstance().getFont("default");

    sf::Text title("== Leaderboard ==", font, 60);
    title.setFillColor(sf::Color(153, 255, 255));
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);
    target.draw(title, states);

    float yOffset = 150.f;
    float lineHeight = 50.f;
    float padding = 20.f;
    float frameWidth = 700.f;
    float frameHeight = std::min(lineHeight * leaderboard.size() + 2 * padding, target.getSize().y - 300.f);
    float frameX = target.getSize().x / 2.f - frameWidth / 2.f;
    float frameY = yOffset - padding;


    sf::RectangleShape frame(sf::Vector2f(frameWidth, frameHeight));
    frame.setPosition(frameX, frameY);
    frame.setFillColor(sf::Color(50, 50, 50, 90));
    frame.setOutlineColor(sf::Color(153, 255, 255));
    frame.setOutlineThickness(4.f);
    target.draw(frame, states);

    int rank = 1;
    float lineY = yOffset;

    for (const auto& entry : leaderboard) {
        std::ostringstream ss;
        ss << rank << ". " << entry.first << " - " << entry.second;

        sf::Text line(ss.str(), font, 36);
        line.setPosition(target.getSize().x / 2.f - line.getLocalBounds().width / 2.f, lineY);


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

    for (size_t i = 0; i < lines.size(); ++i) {
        if (i == highlighted) {
            sf::RectangleShape highlight(sf::Vector2f(bounds[i].width + 20.f, bounds[i].height + 10.f));
            highlight.setFillColor(sf::Color(100, 100, 255, 100));
            highlight.setPosition(bounds[i].left - 10.f, bounds[i].top - 5.f);
            target.draw(highlight, states);
        }
        target.draw(lines[i], states);
    }

    sf::Text exitText("Press any key to leave...", font, 28);
    exitText.setFillColor(sf::Color(200, 200, 200));
    exitText.setPosition(target.getSize().x / 2.f - exitText.getLocalBounds().width / 2.f, frameY + frameHeight + 30.f);

    target.draw(exitText, states);


    //    window.display();
    //    bool waiting = true;
    //
    //    while (waiting) {
    //        sf::Event event;
    //        while (window.pollEvent(event)) {
    //            if (event.type == sf::Event::Closed) {
    //                window.close();
    //                return;
    //            }
    //            if (event.type == sf::Event::KeyPressed || event.type == sf::Event::MouseButtonPressed) {
    //                isChatBlocked.store(false);
    //                screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
    //                return;
    //            }
    //        }
    //
    //
    //        window.clear(sf::Color::Black);
    //        window.draw(title);
    //        window.draw(frame);
    //
    //        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    //
    //        //This part should probably be in the handle event
    //        for (size_t i = 0; i < lines.size(); ++i) {
    //            if (bounds[i].contains(static_cast<sf::Vector2f>(mousePos))) {
    //                sf::RectangleShape highlight(sf::Vector2f(bounds[i].width + 20.f, bounds[i].height + 10.f));
    //                highlight.setFillColor(sf::Color(100, 100, 255, 100));
    //                highlight.setPosition(bounds[i].left - 10.f, bounds[i].top - 5.f);
    //                window.draw(highlight);
    //            }
    //            window.draw(lines[i]);
    //        }
    //
    //        window.draw(exitText);
    //        window.display();
    //    }
}
