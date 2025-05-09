<<<<<<< HEAD
#pragma once
#include "screenInclude.hpp"
#include "screenManager.hpp"
#include "serverConst.hpp"
#include "globalState.hpp"
#include <sstream>
#include <vector>
#include <string>

/**
 * @class LeaderboardScreen
 * @brief Represents the leaderboard screen in the application.
 * 
 * This class is responsible for displaying the leaderboard, fetching data from the server,
 * and handling user interactions on the leaderboard screen. It inherits from the base `Screen` class.
 */
class LeaderboardScreen : public Screen {
private:
    /**
     * @brief Fetches the leaderboard data from the server.
     * 
     * @param serverDB Reference to the database server socket.
     * @return A vector of pairs containing usernames and their corresponding scores.
     */
    std::vector<std::pair<std::string, int>> fetchLeaderboard(sf::TcpSocket& serverDB);

    /**
     * @brief Displays the leaderboard on the screen.
     * 
     * @param target The render target to draw to.
     * @param states The render states to apply during drawing.
     * @param leaderboard The leaderboard data to display.
     */
    void displayLeaderboard(sf::RenderTarget& target, sf::RenderStates states, const std::vector<std::pair<std::string, int>>& leaderboard) const;

    ScreenManager* screenManager; /**< Pointer to the screen manager for handling screen transitions. */
    sf::TcpSocket& serverDB; /**< Reference to the database server socket. */
    sf::RenderWindow& window; /**< Reference to the render window. */

    std::vector<std::pair<std::string, int>> leaderboard; /**< The leaderboard data. */
    int highlighted; /**< The index of the currently highlighted leaderboard entry. */

    mutable std::vector<sf::Text> lines; /**< A vector of text objects for rendering leaderboard entries. */
    mutable std::vector<sf::FloatRect> bounds; /**< A vector of bounding rectangles for the leaderboard entries. */

public:
    /**
     * @brief Constructs a LeaderboardScreen object.
     * 
     * @param screenManager Pointer to the screen manager for handling screen transitions.
     * @param window Reference to the render window.
     * @param serverDB Reference to the database server socket.
     */
    LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window, sf::TcpSocket& serverDB);

    /**
     * @brief Destructor for the LeaderboardScreen class.
     */
    ~LeaderboardScreen();

    /**
     * @brief Handles user input events.
     * 
     * This function processes events such as mouse clicks or keyboard input
     * to interact with the leaderboard screen.
     * 
     * @param event The SFML event to handle.
     */
    void handleEvent(const sf::Event& event) override;

    /**
     * @brief Draws the leaderboard screen elements to the target.
     * 
     * This function is responsible for rendering the leaderboard and its UI components
     * to the specified render target.
     * 
     * @param target The render target to draw to.
     * @param states The render states to apply during drawing.
     */
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};
=======
#pragma once
#include "screenInclude.hpp"
#include "screenManager.hpp"
#include "serverConst.hpp"
#include "globalState.hpp"
#include <sstream>



class LeaderboardScreen: public Screen{
private:
    std::vector<std::pair<std::string, int>> fetchLeaderboard(sf::TcpSocket& serverDB);
    void displayLeaderboard(sf::RenderTarget& target, sf::RenderStates states, const std::vector<std::pair<std::string, int>>& leaderboard) const;

    ScreenManager* screenManager;
    sf::TcpSocket& serverDB;
    sf::RenderWindow& window;

    std::vector<std::pair<std::string, int>> leaderboard;
    int highlighted;

    mutable std::vector<sf::Text> lines;
    mutable std::vector<sf::FloatRect> bounds;
public:
    LeaderboardScreen(ScreenManager* screenManager, sf::RenderWindow& window, sf::TcpSocket& serverDB);
    ~LeaderboardScreen();
    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

>>>>>>> main
