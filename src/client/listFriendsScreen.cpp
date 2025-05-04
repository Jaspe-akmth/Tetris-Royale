#include "../include/listFriendsScreen.hpp"

ListFriendsScreen::ListFriendsScreen(ScreenManager* screenManager, const std::string& currentUsername, sf::TcpSocket& serverDB, sf::RenderWindow& window)
{

    float yOffset = 150.f;
    TextButtonConfig fetchFriendsButtonConfig = {
            .baseConfig = {
                    .position = sf::Vector2f(window.getSize().x / 2.f - 200.f / 2.f, yOffset + 40),
                    .size = sf::Vector2f(200, 50),
                    .color = sf::Color(200, 255, 200),
                    .callback = [this, &window, &serverDB, &currentUsername]() {
                        displayFriendsList(window, ResourceManager::getInstance().getFont("default"), currentUsername, serverDB);
                    }
            },
            .string = "Friends List",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(fetchFriendsButtonConfig);


    TextButtonConfig backButtonConfig = {
            .baseConfig = {
                    .position = sf::Vector2f(window.getSize().x / 2.f - 200.f / 2.f, yOffset + 120),
                    .size = sf::Vector2f(200, 50),
                    .color = sf::Color(200, 200, 200),
                    .callback = [screenManager]() {
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
                    }
            },
            .string = "Back",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);
}

ListFriendsScreen::~ListFriendsScreen() {}

void ListFriendsScreen::handleEvent(const sf::Event& event) {
    for (TextButton& button : buttonVector) {
        button.handleEvent(event);
    }
}

void ListFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    for (const TextButton& button : buttonVector) {
        target.draw(button, states);
    }
}

void ListFriendsScreen::displayFriendsList(sf::RenderWindow& window, const sf::Font& font, const std::string& username, sf::TcpSocket& serverDB) {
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

    window.clear(sf::Color::Black);

    sf::Text title("== Friends List ==", font, 40);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition(window.getSize().x / 2.f - title.getGlobalBounds().width / 2.f, 30);
    window.draw(title);

    float yOffset = 100.f;
    int rank = 1;

    for (const auto& name : friendsList) {
        std::ostringstream ss;
        ss << rank << ". " << name;

        sf::Text line(ss.str(), font, 24);
        line.setFillColor(sf::Color(255, 255, 204));
        line.setPosition(100.f, yOffset);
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
                waiting = false;
                break;
            }
        }
    }
}
