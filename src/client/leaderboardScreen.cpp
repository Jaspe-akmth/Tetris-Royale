#include "../include/leaderboardScreen.hpp"
#include "../include/globalState.hpp"

LeaderboardScreen::LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window, sf::TcpSocket& serverDB){

    float yOffset = 150;
    int rank = 1;

    TextButtonConfig fetchLeaderboardButtonConfig = {
            .baseConfig = {
                    .position = sf::Vector2f(window.getSize().x / 2.f - 200 / 2.f, yOffset + 40),
                    .size = sf::Vector2f(200, 50),
                    .color = sf::Color(200, 255, 200),
                    .callback = [screenManager,this, &window, &serverDB]() {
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

                        displayLeaderboardGUI(window, ResourceManager::getInstance().getFont("default"), leaderboard);
                    }
            },
            .string = "Leaderboard",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(fetchLeaderboardButtonConfig);


    TextButtonConfig backButtonConfig = {
            .baseConfig{
                    .position = sf::Vector2f(window.getSize().x / 2.f - 200 / 2.f, yOffset + 120),
                    .size = sf::Vector2f(200, 50),
                    .color = sf::Color(200, 200, 200),
                    .callback = [screenManager](){
                        isChatBlocked.store(false);
                        screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);
                    }
            },
            .string = "Back",
            .stringColor = sf::Color::Black
    };
    buttonVector.emplace_back(backButtonConfig);
}
LeaderboardScreen::~LeaderboardScreen(){}

void LeaderboardScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
}

void LeaderboardScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}

void LeaderboardScreen::displayLeaderboardGUI(sf::RenderWindow& window, const sf::Font& font, const std::vector<std::pair<std::string, int>>& leaderboard) {
    window.clear(sf::Color::Black);

    sf::Text title("== Leaderboard ==", font, 40);
    title.setFillColor(sf::Color::Cyan);
    title.setPosition(window.getSize().x / 2.f - title.getGlobalBounds().width / 2.f, 30);
    window.draw(title);

    float yOffset = 100.f;
    int rank = 1;

    for (const auto& entry : leaderboard) {
        std::ostringstream ss;
        ss << rank << ". " << entry.first << " - " << entry.second;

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

