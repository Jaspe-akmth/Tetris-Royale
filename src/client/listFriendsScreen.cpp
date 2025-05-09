#include "../include/listFriendsScreen.hpp"

// Constructor: stores references to screen manager, username, DB socket, and SFML window
ListFriendsScreen::ListFriendsScreen(ScreenManager* screenManager, std::string& currentUsername, sf::TcpSocket& serverDB, sf::RenderWindow& window)
        : screenManager(screenManager),
          currentUsername(currentUsername),
          serverDB(serverDB),
          window(window)
{}

// Destructor (nothing to clean up)
ListFriendsScreen::~ListFriendsScreen() {}

// Handles mouse events (click to go back or refresh friends list)
void ListFriendsScreen::handleEvent(const sf::Event& event) {
    // Later will be refactored using a widget system
    switch(event.type){
        case sf::Event::MouseButtonPressed:
            // Return to Friends screen
            isChatBlocked.store(false);
            screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
            break;

        case sf::Event::MouseButtonReleased:
            // Refresh the friends list when mouse is released
            friendsList.clear();
            friendsList = fetchFriendsList(currentUsername, serverDB);
            break;

        default:
            break;
    }
}

// Draw the screen (calls displayFriendsList)
void ListFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    displayFriendsList(target, states, friendsList);
}

// Communicates with the DB server to get the user's friends list
std::vector<std::string> ListFriendsScreen::fetchFriendsList(const std::string& username, sf::TcpSocket& serverDB) {
    sf::Packet packet;
    packet << "Get Friends" << username;
    serverDB.send(packet);

    sf::Packet responsePacket;
    int attempts = 5;

    // Try multiple times in case of delay
    while (attempts-- > 0) {
        if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
            std::string responseType;
            responsePacket >> responseType;

            if (responseType == "FRIENDS") {
                responsePacket >> friendsList; // Direct deserialization of string vector
                break;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    return friendsList;
}

// Displays the friends list inside a centered frame
void ListFriendsScreen::displayFriendsList(sf::RenderTarget& target, sf::RenderStates states, std::vector<std::string> friendsList) const {
    auto font = ResourceManager::getInstance().getFont("default");
    target.clear(sf::Color::Black);

    // Draw title
    sf::Text title("~ Friends List ~", font, 60);
    title.setFillColor(sf::Color(153, 255, 255));
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);
    target.draw(title, states);

    // Layout config
    float yOffset = 150.f;
    float lineHeight = 50.f;
    float padding = 20.f;
    float frameWidth = 600.f;
    float frameHeight = std::min(lineHeight * friendsList.size() + 2 * padding, target.getSize().y - 300.f);
    float frameX = window.getSize().x / 2.f - frameWidth / 2.f;
    float frameY = yOffset - padding;

    // Draw frame behind the friends list
    sf::RectangleShape frame(sf::Vector2f(frameWidth, frameHeight));
    frame.setPosition(frameX, frameY);
    frame.setFillColor(sf::Color(50, 50, 50, 90));
    frame.setOutlineColor(sf::Color(153, 255, 255));
    frame.setOutlineThickness(4.f);
    target.draw(frame, states);

    // Draw each friend name
    float lineY = yOffset;
    for (const auto& name : friendsList) {
        std::ostringstream ss;
        ss << "*  " << name;

        sf::Text line(ss.str(), font, 36);
        line.setFillColor(sf::Color(255, 200, 210)); // Light pink
        line.setPosition(target.getSize().x / 2.f - line.getLocalBounds().width / 2.f, lineY);
        window.draw(line);

        lineY += lineHeight;

        // Stop drawing if list exceeds frame
        if (lineY > frameY + frameHeight - 30)
            break;
    }

    // Exit message at the bottom
    sf::Text exitText("Click anywhere on the screen to leave...", font, 28);
    exitText.setFillColor(sf::Color(200, 200, 200));
    exitText.setPosition(target.getSize().x / 2.f - exitText.getLocalBounds().width / 2.f, frameY + frameHeight + 30.f);
    target.draw(exitText, states);
}
