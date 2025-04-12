#include "../include/displayer.hpp"
#define COLOR_ORANGE 9

Displayer::Displayer(bool colorless): colorless(colorless){
    if(!colorless){
        initColors();
        ::bkgd(7);
    }
}

void Displayer::initColors() {
    start_color();
    use_default_colors();
    init_color(COLOR_ORANGE, 1000, 647, 0);

    init_pair(1, COLOR_RED, -1);
    init_pair(2, COLOR_GREEN, -1);
    init_pair(3, COLOR_YELLOW, -1);
    init_pair(4, COLOR_BLUE, -1);
    init_pair(5, COLOR_MAGENTA, -1);
    init_pair(6, COLOR_CYAN, -1);
    init_pair(7, -1, -1);
    init_pair(8, COLOR_ORANGE, -1);
    init_pair(9, -1, COLOR_WHITE);
}

void Displayer::initWindowGame(int nbPlayer){
    for(int i = 0; i < nbPlayer; ++i){ //should take the number of player
        int x = 2+ 22*(i%4)+1;
        int y = i<4?0:23;
        y++; //+1 Because we have a tearing if we start at 0

        windowsGame.push_back(newwin(23,22,y,x));
        if(i != playerNum)
            box(derwin(windowsGame[i], 22, 22, 0, 0), 0, 0); // Why not directly box(window[i], 0, 0)
        else
            box(derwin(windowsGame[i], 22, 22, 0, 0), '*','*'); //idem

    }
    for(WINDOW* window:windowsGame)	
    {
        wnoutrefresh(window);
    }
    doupdate();
}

void Displayer::initWindowMatchmaking(){
    int height = 30;
    int width = 55;
    int startx = 0;
    int starty = 0; 
    matchmakingWindow = newwin(height, width, starty, startx);
}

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

    // Draw a border around the window
    box(chatWindow, 0, 0);

    // Refresh the window to display the border immediately
    wrefresh(chatWindow);
}

std::vector<WINDOW*> Displayer::getWindowsGame(){
    return windowsGame;
}

WINDOW* Displayer::getWindowMatchmaking(int i){
    return windowsGame[i];
}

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

void Displayer::displayGrid(WINDOW* window, Grid& grid, bool playerNum, bool targetId) {
    if(playerNum)
        box(derwin(window, 22, 22, 0, 0), '*','*');
    else if(targetId)
    {
        wattr_on(window, COLOR_PAIR(getColorPair("red")), nullptr);
        box(derwin(window, 22, 22, 0, 0), '*','*');
    }
    else
        box(derwin(window, 22, 22, 0, 0), 0, 0); 
    int colorPair;
    for(int y=0; y< grid.getHeight(); y++)
    {
        for(int x=0; x < grid.getWidth(); x++)
        {
            if(grid.getGrid()[y][x].getIsPiece())
            {
                if(!colorless)
                {
                    std::string color = grid.getGrid()[y][x].getColor();
                    colorPair = getColorPair(color);
                    wattr_on(window, COLOR_PAIR(colorPair), nullptr);
                }
                mvwaddwstr(window, y+1, x*2+1, L"██");
            }
            else
            {
                mvwaddwstr(window, y+1, (x+0)*2+1, L"  "); //+1 due to the box function who draw a line in 0
            }
        }
    }
    wattr_on(window, COLOR_PAIR(7), nullptr); // 7 == WHITE, -1
}

void Displayer::displayHUD(WINDOW* window, int score, int combo){
    int y, x;	
    getmaxyx(window, y, x); //No Choice to use x, can't use NULL
    std::string res = "Scores: " + std::to_string(score) + " Combo: " + std::to_string(combo);
    mvwaddstr(window, y-1, 0, res.c_str());
}

void Displayer::displayGame(std::vector<Grid>& grids, std::vector<int> scores, std::vector<int> combos, int targetId, bool isFlashed){
    for(size_t i = 0; i < grids.size(); ++i){
        displayGrid(windowsGame[i], grids[i], static_cast<int>(i) == playerNum, static_cast<int>(i) == targetId);
        displayHUD(windowsGame[i], scores[i], combos[i]);
        wnoutrefresh(windowsGame[i]);
    }
    doupdate();
    if(isFlashed)
        ::flash();
}

void Displayer::displayMatchmaking(std::vector<std::string> usernamesPlayers, std::vector<std::string> usernamesObservers, int gamePort){
    mvwprintw(matchmakingWindow, 1, 0, ("Id Server : " + std::to_string(gamePort)).c_str());
    mvwprintw(matchmakingWindow, 1, 18, "Waiting for players...");
    mvwprintw(matchmakingWindow, 2, 18, "Current players:");
    for (size_t i = 0; i < usernamesPlayers.size(); ++i) {
        mvwprintw(matchmakingWindow, 3 + i, 18, "%s", usernamesPlayers[i].c_str());
    }
    mvwprintw(matchmakingWindow, 2, 38, "Current observer:");
    for (size_t i = 0; i < usernamesObservers.size(); ++i) {
        mvwprintw(matchmakingWindow, 3 + i, 38, "%s", usernamesObservers[i].c_str());
    }
    wattron(matchmakingWindow, A_REVERSE);
    mvwprintw(matchmakingWindow, 12, 18, "[Submit]");
    wattroff(matchmakingWindow, A_REVERSE);
    wrefresh(matchmakingWindow);
}

void Displayer::displayPageOfRequestPort(int& port){
    echo();
    mvwprintw(pageOfRequestPort, 2, 0, "Which server pick you?");
    wattron(pageOfRequestPort, A_REVERSE);
    mvwprintw(pageOfRequestPort, 12, 0, "Press enter to send the id that you wish!");
    wmove(pageOfRequestPort, 11, 0);
    wattroff(pageOfRequestPort, A_REVERSE);
    wrefresh(pageOfRequestPort);
    wscanw(pageOfRequestPort, "%d", &port);
    noecho();
    delwin(pageOfRequestPort);
    refresh();
}

void Displayer::setPlayerNum(int newPlayerNum){
    playerNum = newPlayerNum;
}

WINDOW* Displayer::getMatchmakingWindow(){return matchmakingWindow;}

bool Displayer::askIsPlayer(){
    clear();
    WINDOW* window = newwin(40,40,5,5);
    box(window, 0 ,0);
    mvwprintw(window, 2, 2, "What do you want to be :");
    mvwprintw(window, 3, 5, "1. Player");
    mvwprintw(window, 4, 5, "2. Observer");
    char input;
    nodelay(window, false);

    while((input = wgetch(window)))
    {
        if(input == '1' || input == '2')
            return input == '1';
    }
    return false;
}

WINDOW* Displayer::getChatWindow() {
    return chatWindow;
}
