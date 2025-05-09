#include "../include/leaderboardScreen.hpp"

// Constructor: initializes the screen manager, DB socket, and render window
LeaderboardScreen::LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window, sf::TcpSocket& serverDB)
        : screenManager(screenManager),
          serverDB(serverDB),
          window(window),
          highlighted(-1) // No line is highlighted by default
{}

// Destructor (no cleanup needed here)
LeaderboardScreen::~LeaderboardScreen(){}

// Handles user input events
void LeaderboardScreen::handleEvent(const sf::Event& event) {
    switch(event.type){
        case sf::Event::MouseButtonPressed:
            // Clicking anywhere returns to the main screen
            isChatBlocked.store(false);
            screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
            break;

        case sf::Event::MouseButtonReleased:
            // Refresh the leaderboard when mouse button is released
            leaderboard = fetchLeaderboard(serverDB);
            break;

        case sf::Event::MouseMoved: {
            // Update which leaderboard line is hovered over
            sf::Vector2f mousePos = {static_cast<float>(event.mouseMove.x), static_cast<float>(event.mouseMove.y)};
            for(size_t i = 0; i < lines.size(); ++i){
                if (bounds[i].contains(mousePos)){
                    highlighted = static_cast<int>(i);
                }
            }
            break;
        }

        default:
            break;
    }
}

// Draws the leaderboard screen
void LeaderboardScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    displayLeaderboard(target, states, leaderboard);
}

// Fetch leaderboard data from the database server
std::vector<std::pair<std::string, int>> LeaderboardScreen::fetchLeaderboard(sf::TcpSocket& serverDB) {
    std::vector<std::pair<std::string, int>> leaderboard;
    sf::Packet packet;
    packet << "Get LB"; // Request leaderboard
    serverDB.send(packet);
    sf::Packet responsePacket;

    int attempts = 5;

    // Try to receive a valid response (up to 5 attempts)
    while (attempts-- > 0) {
        if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
            std::string responseType;
            responsePacket >> responseType;

            if (responseType == "LB") {
                sf::Uint32 count;
                responsePacket >> count;

                // Parse each leaderboard entry
                for (sf::Uint32 i = 0; i < count; ++i) {
                    std::string username;
                    int score;

                    if (!(responsePacket >> username >> score)) {
                        break;
                    }
                    leaderboard.emplace_back(username, score);
                }

                break; // Exit loop on successful response
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200)); // Wait before retrying
    }

    return leaderboard;
}

// Render the leaderboard UI
void LeaderboardScreen::displayLeaderboard(sf::RenderTarget& target, sf::RenderStates states, const std::vector<std::pair<std::string, int>>& leaderboard) const {
    target.clear(sf::Color::Black);
    auto font = ResourceManager::getInstance().getFont("default");

    // Draw title
    sf::Text title("== Leaderboard ==", font, 60);
    title.setFillColor(sf::Color(153, 255, 255));
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);
    target.draw(title, states);

    // Setup layout variables
    float yOffset = 150.f;
    float lineHeight = 50.f;
    float padding = 20.f;
    float frameWidth = 700.f;
    float frameHeight = std::min(lineHeight * leaderboard.size() + 2 * padding, target.getSize().y - 300.f);
    float frameX = target.getSize().x / 2.f - frameWidth / 2.f;
    float frameY = yOffset - padding;

    // Draw frame behind leaderboard entries
    sf::RectangleShape frame(sf::Vector2f(frameWidth, frameHeight));
    frame.setPosition(frameX, frameY);
    frame.setFillColor(sf::Color(50, 50, 50, 90));
    frame.setOutlineColor(sf::Color(153, 255, 255));
    frame.setOutlineThickness(4.f);
    target.draw(frame, states);

    // Draw each leaderboard entry
    int rank = 1;
    float lineY = yOffset;
    lines.clear();  // Clear previously stored texts and bounds
    bounds.clear();

    for (const auto& entry : leaderboard) {
        std::ostringstream ss;
        ss << rank << ". " << entry.first << " - " << entry.second;

        sf::Text line(ss.str(), font, 36);
        line.setPosition(target.getSize().x / 2.f - line.getLocalBounds().width / 2.f, lineY);

        // Color medals for top 3
        if (rank == 1) line.setFillColor(sf::Color(255, 215, 0));       // Gold
        else if (rank == 2) line.setFillColor(sf::Color(192, 192, 192)); // Silver
        else if (rank == 3) line.setFillColor(sf::Color(205, 127, 50));  // Bronze
        else line.setFillColor(sf::Color::White);

        lines.push_back(line);               // Store for hover effect
        bounds.push_back(line.getGlobalBounds());

        lineY += lineHeight;
        ++rank;

        // Stop drawing if space exceeded
        if (lineY > frameY + frameHeight - 30)
            break;
    }

    // Highlight hovered entry
    for (size_t i = 0; i < lines.size(); ++i) {
        if (static_cast<int>(i) == highlighted) {
            sf::RectangleShape highlight(sf::Vector2f(bounds[i].width + 20.f, bounds[i].height + 10.f));
            highlight.setFillColor(sf::Color(100, 100, 255, 100));
            highlight.setPosition(bounds[i].left - 10.f, bounds[i].top - 5.f);
            target.draw(highlight, states);
        }
        target.draw(lines[i], states);
    }

    // Draw instruction to exit
    sf::Text exitText("Click anywhere on the screen to leave...", font, 28);
    exitText.setFillColor(sf::Color(200, 200, 200));
    exitText.setPosition(target.getSize().x / 2.f - exitText.getLocalBounds().width / 2.f, frameY + frameHeight + 30.f);
    target.draw(exitText, states);
}
