#include "../include/listFriendsScreen.hpp"

ListFriendsScreen::ListFriendsScreen(ScreenManager* screenManager, std::string& currentUsername, sf::TcpSocket& serverDB, sf::RenderWindow& window)
: screenManager(screenManager),
  currentUsername(currentUsername),
  serverDB(serverDB),
  window(window)
{}

ListFriendsScreen::~ListFriendsScreen() {}

void ListFriendsScreen::handleEvent(const sf::Event& event) {
    //Warning du handle sera gérer quand j'aurais fait la classe widget et forcerait un vecteur de widget qui pourra être vide 
    switch(event.type){
        case sf::Event::MouseButtonPressed:
            screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
            break;
        case sf::Event::MouseButtonReleased:
            friendsList.clear();
            friendsList = fetchFriendsList(currentUsername, serverDB);
            break;
        default:
            break;
    }
}

void ListFriendsScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    displayFriendsList(target, states, friendsList);
}

std::vector<std::string> ListFriendsScreen::fetchFriendsList(const std::string& username, sf::TcpSocket& serverDB) {
    sf::Packet packet;
    packet << "Get Friends" << username;
    serverDB.send(packet);

    sf::Packet responsePacket;

    int attempts = 5;


    while (attempts-- > 0) {
        if (serverDB.receive(responsePacket) == sf::Socket::Done && responsePacket.getDataSize() > 0) {
            std::string responseType;
            responsePacket >> responseType;
            if (responseType == "FRIENDS") {
                responsePacket >> friendsList;

                break;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    return friendsList;
}

void ListFriendsScreen::displayFriendsList(sf::RenderTarget& target, sf::RenderStates states, std::vector<std::string> friendsList) const {
    auto font = ResourceManager::getInstance().getFont("default");
    target.clear(sf::Color::Black);

    sf::Text title("~ Friends List ~", font, 60);
    title.setFillColor(sf::Color(153, 255, 255));
    title.setPosition(window.getSize().x / 2.f - title.getLocalBounds().width / 2.f, 50);
    target.draw(title, states);

    float yOffset = 150.f;
    float lineHeight = 50.f;
    float padding = 20.f;
    float frameWidth = 600.f;
    float frameHeight = std::min(lineHeight * friendsList.size() + 2 * padding, target.getSize().y - 300.f);
    float frameX = window.getSize().x / 2.f - frameWidth / 2.f;
    float frameY = yOffset - padding;


    sf::RectangleShape frame(sf::Vector2f(frameWidth, frameHeight));
    frame.setPosition(frameX, frameY);
    frame.setFillColor(sf::Color(50, 50, 50, 90));
    frame.setOutlineColor(sf::Color(153, 255, 255));
    frame.setOutlineThickness(4.f);
    target.draw(frame, states);

    float lineY = yOffset;

    for (const auto& name : friendsList) {
        std::ostringstream ss;
        ss << "*  " << name;

        sf::Text line(ss.str(), font, 36);
        line.setFillColor(sf::Color(255, 200, 210));
        line.setPosition(target.getSize().x / 2.f - line.getLocalBounds().width / 2.f, lineY);
        window.draw(line);

        lineY += lineHeight;


        if (lineY > frameY + frameHeight - 30)
            break;
    }

    sf::Text exitText("Press any key to leave...", font, 28);
    exitText.setFillColor(sf::Color(200, 200, 200));
    exitText.setPosition(target.getSize().x / 2.f - exitText.getLocalBounds().width / 2.f, frameY + frameHeight + 30.f);
    target.draw(exitText, states);

    //    window.display();

    //    bool waiting = true;
    //    while (waiting) {
    //        sf::Event event;
    //        while (window.pollEvent(event)) {
    //            if (event.type == sf::Event::KeyPressed || event.type == sf::Event::MouseButtonPressed) {
    //                isChatBlocked.store(false);
    //                screenManager->setCurrentScreen(ScreenManager::TypeScreen::FriendsScreen);
    //                return;
    //            }
    //        }
    //    }
}
