#include "../include/listFriendsScreen.hpp"

ListFriendsScreen::ListFriendsScreen(ScreenManager* screenManager, const std::string& username, sf::TcpSocket& socket)
        : screenManager(screenManager), currentUsername(username), serverDB(socket)
{
    font.loadFromFile("src/resources/fonts/Wallpoet-Regular.ttf");


    TextButtonConfig backButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(700, 700),
                    .size = sf::Vector2f(200, 50),
                    .color = sf::Color(255, 105, 97),
                    .callback = [screenManager]() {
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
                    }
            },
            .string = "Back",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);

    fetchFriendsList();
}

ListFriendsScreen::~ListFriendsScreen() {}

void ListFriendsScreen::handleEvent(const sf::Event& event) {
    for (TextButton& button : buttonVector)
        button.handleEvent(event);
}

void ListFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    for (const auto& text : friendTexts)
        target.draw(text, states);
    for (const TextButton& button : buttonVector)
        target.draw(button, states);
}

void ListFriendsScreen::fetchFriendsList() {
    friendTexts.clear();

    sf::Text title;
    title.setFont(font);
    title.setString("Friends List");
    title.setCharacterSize(36);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition(100, 30);
    friendTexts.push_back(title);

    sf::Packet packet;
    packet << "Get Friends" << currentUsername;
    serverDB.send(packet);

    sf::Packet response;

    int attempts = 3;
    while (attempts-- > 0) {
        if (serverDB.receive(response) == sf::Socket::Done && response.getDataSize() > 0) {
            break;
        }
    }

    std::vector<std::string> friendsList;
    response >> friendsList;


    for (size_t i = 0; i < friendsList.size(); ++i) {
        sf::Text text;
        text.setFont(font);
        text.setString(friendsList[i]);
        text.setCharacterSize(28);
        text.setFillColor(sf::Color::White);
        text.setPosition(100, 100 + i * 40);
        friendTexts.push_back(text);
    }
}
