#include "../include/listFriendsScreen.hpp"

ListFriendsScreen::ListFriendsScreen(ScreenManager* screenManager, std::string& currentUsername, sf::TcpSocket& serverDB, sf::RenderWindow& window)
: screenManager(screenManager),
  currentUsername(currentUsername),
  serverDB(serverDB),
  window(window)
{}

ListFriendsScreen::~ListFriendsScreen() {}

void ListFriendsScreen::handleEvent(const sf::Event& event) {}

void ListFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {}

void ListFriendsScreen::onEnter() {
    std::vector<std::string> friendsList = fetchFriendsList(currentUsername, serverDB);
    displayFriendsList(window, ResourceManager::getInstance().getFont("default"), friendsList);
}

std::vector<std::string> ListFriendsScreen::fetchFriendsList(const std::string& username, sf::TcpSocket& serverDB) {
    std::vector<std::string> friendsList;
    sf::Packet packet;
    packet << "Get Friends" << username;
    serverDB.send(packet);

    sf::Packet responsePacket;

    int attempts = 5;
    bool receivedData = false;

    while (attempts-- > 0) {
        if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
            std::string responseType;
            responsePacket >> responseType;
            if (responseType == "FRIENDS") {
                responsePacket >> friendsList;
                receivedData = true;
                break;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    return friendsList;
}

void ListFriendsScreen::displayFriendsList(sf::RenderWindow& window, const sf::Font& font, std::vector<std::string> friendsList) {
    window.clear(sf::Color::Black);


    sf::Text title("~ Friends List ~", font, 60);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);
    window.draw(title);

    float yOffset = 150.f;
    float lineHeight = 50.f;
    float padding = 20.f;
    float frameWidth = 600.f;
    float frameHeight = std::min(lineHeight * friendsList.size() + 2 * padding, window.getSize().y - 300.f);
    float frameX = window.getSize().x / 2.f - frameWidth / 2.f;
    float frameY = yOffset - padding;


    sf::RectangleShape frame(sf::Vector2f(frameWidth, frameHeight));
    frame.setPosition(frameX, frameY);
    frame.setFillColor(sf::Color(50, 50, 50, 150));
    frame.setOutlineColor(sf::Color::Cyan);
    frame.setOutlineThickness(4.f);
    window.draw(frame);

    int rank = 1;
    float lineY = yOffset;

    for (const auto& name : friendsList) {
        std::ostringstream ss;
        ss << rank << ". " << name;


        sf::Text line(ss.str(), font, 36);
        line.setFillColor(sf::Color::White);
        line.setPosition(window.getSize().x / 2.f - line.getLocalBounds().width / 2.f, lineY);
        window.draw(line);

        lineY += lineHeight;
        ++rank;

        if (lineY > frameY + frameHeight - 30)
            break;
    }


    sf::Text exitText("Press any key to leave...", font, 28);
    exitText.setFillColor(sf::Color(200, 200, 200));
    exitText.setPosition(window.getSize().x / 2.f - exitText.getLocalBounds().width / 2.f, frameY + frameHeight + 30.f);
    window.draw(exitText);

    window.display();

    bool waiting = true;
    while (waiting) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::KeyPressed || event.type == sf::Event::MouseButtonPressed) {
                isChatBlocked.store(false);
                screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
                return;
            }
        }
    }
}
