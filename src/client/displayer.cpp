#include "../include/displayer.hpp"
#define COLOR_ORANGE 9 // Define a custom color index for orange

// Constructor for Displayer, optionally disables colors
Displayer::Displayer(bool colorless): colorless(colorless){
    if(!colorless){
        initColors();           // Initialize color pairs
        ::bkgd(7);              // Set default background
    }
}

// Initialize color pairs for ncurses
void Displayer::initColors() {
    start_color();              // Enable color functionality
    use_default_colors();       // Allow default terminal background
    init_color(COLOR_ORANGE, 1000, 647, 0); // Define RGB value for orange

    // Initialize color pairs: foreground, background (-1 = default)
    init_pair(1, COLOR_RED, -1);
    init_pair(2, COLOR_GREEN, -1);
    init_pair(3, COLOR_YELLOW, -1);
    init_pair(4, COLOR_BLUE, -1);
    init_pair(5, COLOR_MAGENTA, -1);
    init_pair(6, COLOR_CYAN, -1);
    init_pair(7, -1, -1);           // Default color
    init_pair(8, COLOR_ORANGE, -1); // Custom orange
    init_pair(9, -1, COLOR_WHITE);  // White background
}

// Initialize game windows for each player
void Displayer::initWindowGame(int nbPlayer){
    for(int i = 0; i < nbPlayer; ++i){
        int x = 2 + 22 * (i % 4) + 1;
        int y = i < 4 ? 0 : 23;
        y++; // Prevent tearing at the top

        // Create new window for player i
        windowsGame.push_back(newwin(23, 22, y, x));

        // Draw border: different for local player
        if(i != playerNum)
            box(derwin(windowsGame[i], 22, 22, 0, 0), 0, 0);
        else
            box(derwin(windowsGame[i], 22, 22, 0, 0), '*','*');
    }

    // Refresh all windows efficiently
    for(WINDOW* window : windowsGame){
        wnoutrefresh(window);
    }
    doupdate();
}

// Initialize window used during matchmaking phase
void Displayer::initWindowMatchmaking(){
    int height = 30;
    int width = 55;
    int startx = 0;
    int starty = 0;
    matchmakingWindow = newwin(height, width, starty, startx);
}

// Initialize the chat window in the bottom-right corner
void Displayer::initWindowChat() {
    Logger::add("Displayer", ::COLS);
    Logger::add("Displayer", ::LINES);
    int screenHeight, screenWidth;
    getmaxyx(stdscr, screenHeight, screenWidth);

    int chatHeight = 10;
    int chatWidth = 40;
    int x = screenWidth - chatWidth - 1;
    int y = 5;

    Logger::add("Displayer", x);
    Logger::add("Displayer", y);
    Logger::add("Displayer", screenWidth);
    Logger::add("Displayer", screenHeight);
    Logger::add("Displayer", ::COLS);
    Logger::add("Displayer", ::LINES);

    chatWindow = newwin(chatHeight, chatWidth, y, x);

    // Draw border and show it immediately
    box(chatWindow, 0, 0);
    wrefresh(chatWindow);
}

// Return all game windows
std::vector<WINDOW*> Displayer::getWindowsGame(){
    return windowsGame;
}

// Get a specific player's window (used for matchmaking?)
WINDOW* Displayer::getWindowMatchmaking(int i){
    return windowsGame[i];
}

// Map color name to its ncurses color pair index
int Displayer::getColorPair(const std::string& color) {
    static std::unordered_map<std::string, int> colorMap = {
            {"red", 1},
            {"green", 2},
            {"yellow", 3},
            {"blue", 4},
            {"magenta", 5},
            {"cyan", 6},
            {"white", 7},
            {"orange", 8},
    };
    return colorMap[color];
}

// Display a grid inside a window
void Displayer::displayGrid(WINDOW* window, Grid& grid, bool playerNum, bool targetId) {
    if(playerNum)
        box(derwin(window, 22, 22, 0, 0), '*','*');
    else if(targetId) {
        wattr_on(window, COLOR_PAIR(getColorPair("red")), nullptr);
        box(derwin(window, 22, 22, 0, 0), '*','*');
    } else {
        box(derwin(window, 22, 22, 0, 0), 0, 0);
    }

    int colorPair;
    for(int y = 0; y < grid.getHeight(); y++) {
        for(int x = 0; x < grid.getWidth(); x++) {
            if(grid.getGrid()[y][x].getIsPiece()) {
                if(!colorless) {
                    std::string color = grid.getGrid()[y][x].getColor();
                    colorPair = getColorPair(color);
                    wattr_on(window, COLOR_PAIR(colorPair), nullptr);
                }
                // Draw filled block
                mvwaddwstr(window, y+1, x*2+1, L"██");
            } else {
                // Draw empty space
                mvwaddwstr(window, y+1, x*2+1, L"  ");
            }
        }
    }

    // Reset color to default
    wattr_on(window, COLOR_PAIR(7), nullptr);
}

// Display player's HUD (score and combo)
void Displayer::displayHUD(WINDOW* window, int score, int combo){
    int y, x;
    getmaxyx(window, y, x);
    std::string res = "Scores: " + std::to_string(score) + " Combo: " + std::to_string(combo);
    mvwaddstr(window, y - 1, 0, res.c_str());
}

// Display the entire game state
void Displayer::displayGame(std::vector<Grid>& grids, std::vector<int> scores, std::vector<int> combos, int targetId, bool isFlashed){
    for(size_t i = 0; i < grids.size(); ++i){
        displayGrid(windowsGame[i], grids[i], static_cast<int>(i) == playerNum, static_cast<int>(i) == targetId);
        displayHUD(windowsGame[i], scores[i], combos[i]);
        wnoutrefresh(windowsGame[i]);
    }
    doupdate();
    if(isFlashed)
        ::flash(); // Blink screen if needed
}

// Display the matchmaking UI with player and observer lists
void Displayer::displayMatchmaking(std::vector<std::string> usernamesPlayers, std::vector<std::string> usernamesObservers, int gamePort){
    mvwprintw(matchmakingWindow, 1, 0, "Id Server : %d", gamePort);
    mvwprintw(matchmakingWindow, 1, 18, "Waiting for players...");
    mvwprintw(matchmakingWindow, 2, 18, "Current players:");
    for (size_t i = 0; i < usernamesPlayers.size(); ++i) {
        mvwprintw(matchmakingWindow, 3 + i, 18, "%s", usernamesPlayers[i].c_str());
    }
    mvwprintw(matchmakingWindow, 2, 38, "Current observer:");
    for (size_t i = 0; i < usernamesObservers.size(); ++i) {
        mvwprintw(matchmakingWindow, 3 + i, 38, "%s", usernamesObservers[i].c_str());
    }

    // Highlight the Submit button
    wattron(matchmakingWindow, A_REVERSE);
    mvwprintw(matchmakingWindow, 12, 18, "[Submit]");
    wattroff(matchmakingWindow, A_REVERSE);
    wrefresh(matchmakingWindow);
}

// Ask the user to enter the server port ID
void Displayer::displayPageOfRequestPort(int& port){
    echo(); // Show user input
    mvwprintw(pageOfRequestPort, 2, 0, "Which server pick you?");
    wattron(pageOfRequestPort, A_REVERSE);
    mvwprintw(pageOfRequestPort, 12, 0, "Press enter to send the id that you wish!");
    wmove(pageOfRequestPort, 11, 0);
    wattroff(pageOfRequestPort, A_REVERSE);
    wrefresh(pageOfRequestPort);
    wscanw(pageOfRequestPort, "%d", &port); // Scan input
    noecho(); // Hide input again
    delwin(pageOfRequestPort); // Destroy window
    refresh(); // Refresh screen
}

// Set the local player's number (used for highlighting their grid)
void Displayer::setPlayerNum(int newPlayerNum){
    playerNum = newPlayerNum;
}

// Getter for the matchmaking window
WINDOW* Displayer::getMatchmakingWindow(){
    return matchmakingWindow;
}

// Ask the user to choose between player and observer
bool Displayer::askIsPlayer(){
    clear();
    WINDOW* window = newwin(40, 40, 5, 5);
    box(window, 0 ,0);
    mvwprintw(window, 2, 2, "What do you want to be :");
    mvwprintw(window, 3, 5, "1. Player");
    mvwprintw(window, 4, 5, "2. Observer");

    char input;
    nodelay(window, false); // Wait for user input

    while((input = wgetch(window)))
    {
        if(input == '1' || input == '2')
            return input == '1'; // Return true for player, false for observer
    }
    return false;
}

// Getter for the chat window
WINDOW* Displayer::getChatWindow() {
    return chatWindow;
}
