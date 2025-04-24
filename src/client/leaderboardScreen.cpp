#include "../include/leaderboardScreen.hpp"

LeaderboardScreen::LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window, sf::TcpSocket& serverDB): serverDB(serverDB){
    
    TextButtonConfig leaderboardTitleButtonConfig = {
        .baseConfig{
            .position = sf::Vector2f(window.getSize().x / 2.f - 400 / 2.f, 50),
            .size = sf::Vector2f(400, 50),
            .color = sf::Color(173, 216, 230),
        },
        .string = "=== Leaderboard ===",
        .stringColor = sf::Color::White
    };
    buttonVector.emplace_back(leaderboardTitleButtonConfig);
    //buttonVector.back().setPosition(sf::Vector2f(window.getSize().x / 2.f - buttonVector.getLocalBounds().width / 2.f, 50)); 

    float yOffset = 150;
    int rank = 1;

    //need to add inputBox for to show the leaderboard  

    
    TextButtonConfig backButtonConfig = {
            .baseConfig{
                .position = sf::Vector2f(window.getSize().x / 2.f - 200 / 2.f, yOffset + 40),
                .size = sf::Vector2f(200, 50),
                .color = sf::Color(200, 200, 200),
                .callback = [screenManager](){screenManager->setCurrentScreen(ScreenManager::TypeScreen::MainScreen);}
            },
            .string = "Back",
            .stringColor = sf::Color::Black
        };
    buttonVector.emplace_back(backButtonConfig);
}
LeaderboardScreen::~LeaderboardScreen(){}

void LeaderboardScreen::fetchLD(){
    sf::Packet packet;
    packet << "Get LB";
    serverDB.send(packet);

    sf::Packet responsePacket;

    int attempts = 3; 
    while (attempts-- > 0) { 
        if (serverDB.receive(responsePacket) == sf::Socket::Done &&
                responsePacket.getDataSize() > 0) { 
            break;
        }    
    }    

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
}

void LeaderboardScreen::displayLD(sf::RenderTarget& target, sf::RenderStates states, const std::vector<std::pair<std::string, int>>& leaderboard) const{
    float yOffset = 150;
    int rank = 1;

    for (const auto& entry : leaderboard) {
        sf::Text line;
        line.setFont(ResourceManager::getInstance().getFont("default"));
        line.setCharacterSize(28);
        line.setFillColor(sf::Color(255, 255, 204));

        std::ostringstream oss;
        oss << rank++ << ". " << entry.first << " : " << entry.second;
        line.setString(oss.str());
        line.setPosition(target.getSize().x / 2.f - line.getLocalBounds().width / 2.f, yOffset);
        yOffset += 40;

        target.draw(line, states);
    }
}

void LeaderboardScreen::handleEvent(const sf::Event& event){
    for(TextButton& button:buttonVector){
        button.handleEvent(event);
    }
} 

void LeaderboardScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    displayLD(target, states, leaderboard);
    for(TextButton button:buttonVector){
        target.draw(button, states);
    }
}
